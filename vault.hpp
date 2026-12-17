#pragma once
#include <windows.h>

#include <algorithm>
#include <bcrypt.h>
#include <stdexcept>
#include <string>
#include <vector>
#include <wincrypt.h>
#include <winioctl.h>

using Bytes = std::vector<BYTE>;
using Path = std::wstring;
inline void require(bool ok, const char *msg)
{
    if (!ok)
        throw std::runtime_error(msg);
}
struct Handle
{
    HANDLE h;
    explicit Handle(HANDLE x) : h(x)
    {
    }
    Handle(const Handle &) = delete;
    ~Handle()
    {
        if (h != INVALID_HANDLE_VALUE)
            CloseHandle(h);
    }
    bool valid() const
    {
        return h != INVALID_HANDLE_VALUE;
    }
};
struct Secret : Bytes
{
    using Bytes::Bytes;
    Secret() = default;
    Secret(Secret &&) = default;
    Secret(const Secret &) = delete;
    void wipe()
    {
        if (size())
            SecureZeroMemory(data(), size());
        clear();
    }
    ~Secret()
    {
        wipe();
    }
};
inline Secret readBytes(const Path &path, DWORD cap)
{
    Handle file(CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                            FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    BY_HANDLE_FILE_INFORMATION info{};
    require(file.valid() && GetFileInformationByHandle(file.h, &info) &&
                !(info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)),
            "Cannot read a regular file. Check the key and file location.");
    require(!info.nFileSizeHigh && info.nFileSizeLow <= cap, "File exceeds the size limit.");
    Secret result(info.nFileSizeLow);
    DWORD n = 0;
    require(result.empty() || (ReadFile(file.h, result.data(), DWORD(result.size()), &n, nullptr) &&
                               n == result.size()),
            "File read failed.");
    return result;
}
inline void writeNew(const Path &path, const Bytes &bytes)
{
    Handle file(CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL,
                            nullptr));
    require(file.valid(), "Cannot create file. Choose a new name or check drive permissions. Existing "
                          "files are never replaced.");
    DWORD n = 0;
    require((bytes.empty() ||
             (WriteFile(file.h, bytes.data(), DWORD(bytes.size()), &n, nullptr) && n == bytes.size())) &&
                FlushFileBuffers(file.h),
            "Write failed. An incomplete output may remain. Keep the original.");
}
class UsbKey
{
    Path root;
    Path name() const
    {
        return root + L"VESTIGE-KEY.v1";
    }
    DWORD volume() const
    {
        require(root.size() == 3 && root[1] == L':' && root[2] == L'\\', "Select a USB drive.");
        Path device = L"\\\\.\\" + root.substr(0, 2);
        Handle disk(CreateFileW(device.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                OPEN_EXISTING, 0, nullptr));
        STORAGE_PROPERTY_QUERY q{};
        q.PropertyId = StorageDeviceProperty;
        q.QueryType = PropertyStandardQuery;
        alignas(STORAGE_DEVICE_DESCRIPTOR) BYTE buffer[4096]{};
        DWORD n = 0, serial = 0;
        require(
            disk.valid() &&
                DeviceIoControl(disk.h, IOCTL_STORAGE_QUERY_PROPERTY, &q, sizeof q, buffer,
                                sizeof buffer, &n, nullptr) &&
                n >= sizeof(STORAGE_DEVICE_DESCRIPTOR) &&
                reinterpret_cast<STORAGE_DEVICE_DESCRIPTOR *>(buffer)->BusType == BusTypeUsb &&
                GetVolumeInformationW(root.c_str(), nullptr, 0, &serial, nullptr, nullptr, nullptr, 0),
            "USB storage volume unavailable.");
        return serial;
    }

  public:
    explicit UsbKey(Path drive) : root(std::move(drive))
    {
    }
    bool available() const
    {
        try
        {
            volume();
            return true;
        }
        catch (...)
        {
            return false;
        }
    }
    Secret load() const
    {
        auto serial = volume();
        auto key = readBytes(name(), 32);
        require(key.size() == 32 && serial == volume(), "Invalid USB key or changed volume.");
        Secret entropy(36);
        memcpy(entropy.data(), key.data(), 32);
        memcpy(entropy.data() + 32, &serial, 4);
        return entropy;
    }
    void enroll() const
    {
        volume();
        Secret random(32);
        require(BCryptGenRandom(nullptr, random.data(), 32, BCRYPT_USE_SYSTEM_PREFERRED_RNG) == 0,
                "Windows random number generator failed.");
        writeNew(name(), random);
        auto check = load();
        require(std::equal(random.begin(), random.end(), check.begin()), "Key verification failed.");
    }
};
class CaseVault
{
    Secret session;
    Secret plain;
    Path drive;
    struct Output
    {
        DATA_BLOB blob{};
        ~Output()
        {
            if (blob.pbData)
            {
                SecureZeroMemory(blob.pbData, blob.cbData);
                LocalFree(blob.pbData);
            }
        }
    };
    static Secret transform(Secret &input, Secret &key, bool seal)
    {
        DATA_BLOB in{DWORD(input.size()), input.data()}, extra{DWORD(key.size()), key.data()};
        Output out;
        BOOL ok = seal ? CryptProtectData(&in, L"Vestige 1", &extra, nullptr, nullptr,
                                          CRYPTPROTECT_UI_FORBIDDEN, &out.blob)
                       : CryptUnprotectData(&in, nullptr, &extra, nullptr, nullptr,
                                            CRYPTPROTECT_UI_FORBIDDEN, &out.blob);
        require(ok && out.blob.cbData,
                "Protection failed. Check Windows profile, USB key and file integrity.");
        return Secret(out.blob.pbData, out.blob.pbData + out.blob.cbData);
    }

  public:
    static constexpr DWORD limit = 16 * 1024 * 1024;
    static void seal(const Path &root, const Path &src, const Path &dest)
    {
        auto key = UsbKey(root).load();
        auto input = readBytes(src, limit);
        require(!input.empty(), "Choose a nonempty file.");
        auto cipher = transform(input, key, true);
        auto again = UsbKey(root).load();
        require(again == key && transform(cipher, again, false) == input,
                "Round-trip verification failed.");
        writeNew(dest, cipher);
        require(readBytes(dest, limit + 65536) == cipher,
                "Output verification failed. Keep your original.");
    }
    void open(const Path &root, const Path &src)
    {
        lock();
        auto key = UsbKey(root).load();
        auto cipher = readBytes(src, limit + 65536);
        auto decoded = transform(cipher, key, false);
        require(decoded.size() <= limit && UsbKey(root).load() == key,
                "Drive changed or file too large.");
        drive = root;
        session.swap(key);
        plain.swap(decoded);
    }
    bool present() const
    {
        if (session.empty())
            return false;
        try
        {
            return UsbKey(drive).load() == session;
        }
        catch (...)
        {
            return false;
        }
    }
    bool active() const
    {
        return !session.empty();
    }
    const Bytes &view() const
    {
        return plain;
    }
    void restore(const Path &dest) const
    {
        require(present(), "Key disconnected. Restore cancelled.");
        writeNew(dest, plain);
    }
    void lock()
    {
        session.wipe();
        plain.wipe();
        drive.clear();
    }
};
