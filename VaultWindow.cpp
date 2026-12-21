#ifndef UNICODE
#define UNICODE
#endif
#define NOMINMAX
#include "vault.hpp"
#include <commdlg.h>
#include <dbt.h>
#include <wtsapi32.h>

namespace
{
CaseVault vault;
HWND window, drive, status, restore, lockButton;
HFONT normal, mono, title;
HBRUSH bg = CreateSolidBrush(RGB(14, 17, 20)), panel = CreateSolidBrush(RGB(24, 30, 34));
constexpr COLORREF gold = RGB(237, 178, 89), text = RGB(210, 220, 224);
Path preview;
int scrollLine = 0;
void message(const wchar_t *s)
{
    SetWindowTextW(status, s);
}
void refreshView()
{
    EnableWindow(restore, vault.active());
    EnableWindow(lockButton, vault.active());
    InvalidateRect(window, nullptr, TRUE);
    UpdateWindow(window);
}
void lockNow()
{
    vault.lock();
    if (!preview.empty())
        SecureZeroMemory(preview.data(), preview.size() * sizeof(wchar_t));
    preview.clear();
    scrollLine = 0;
    message(L"LOCKED    /    Open a protected case with its original USB key.");
    refreshView();
}
Path selected()
{
    wchar_t value[20]{};
    GetWindowTextW(drive, value, 20);
    require(wcslen(value) == 3, "Connect a USB storage drive, then use Refresh.");
    return value;
}
void scan()
{
    SendMessageW(drive, CB_RESETCONTENT, 0, 0);
    DWORD drives = GetLogicalDrives();
    for (int i = 0; i < 26; i++)
        if ((drives >> i) & 1)
        {
            Path root = L"A:\\";
            root[0] = wchar_t('A' + i);
            if (UsbKey(root).available())
                SendMessageW(drive, CB_ADDSTRING, 0, (LPARAM)root.c_str());
        }
    if (SendMessageW(drive, CB_SETCURSEL, 0, 0) == CB_ERR)
        message(L"NO USB    /    Connect a USB flash drive, then use Refresh.");
    else
        message(L"READY    /    Select the correct drive. Register a new key only once.");
}
Path choose(bool save, bool encrypted)
{
    wchar_t buffer[1024]{};
    OPENFILENAMEW of{};
    of.lStructSize = sizeof of;
    of.hwndOwner = window;
    of.lpstrFile = buffer;
    of.nMaxFile = 1024;
    of.lpstrFilter = encrypted ? L"FINDCRIME vault (*.vst)\0*.vst\0\0" : L"All files\0*.*\0\0";
    of.lpstrDefExt = encrypted ? L"vst" : nullptr;
    of.lpstrTitle = save ? (encrypted ? L"Save encrypted copy under a new name"
                                      : L"Restore unprotected copy with original extension")
                         : (encrypted ? L"Open protected case"
                                      : L"Select a FINDCRIME report, ZIP or file up to 16 MiB");
    of.Flags = OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | (save ? 0 : OFN_FILEMUSTEXIST);
    return (save ? GetSaveFileNameW(&of) : GetOpenFileNameW(&of)) ? Path(buffer) : Path();
}
void preparePreview()
{
    auto &data = vault.view();
    int count = 0;
    if (data.size() <= 256 * 1024 && std::find(data.begin(), data.end(), 0) == data.end())
        count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (LPCSTR)data.data(), int(data.size()),
                                    nullptr, 0);
    if (count)
    {
        preview.resize(count);
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (LPCSTR)data.data(), int(data.size()),
                            preview.data(), count);
    }
    else
        preview = L"Binary or large file. Text preview unavailable.\nUse Restore copy to save it "
                  L"outside the vault.";
    message(L"OPEN    /    USB monitored. Use the mouse wheel to scroll.");
    refreshView();
}
void command(int id)
{
    if (id == 6)
    {
        lockNow();
        return;
    }
    if (id == 5)
    {
        if (!vault.active())
            return;
        if (MessageBoxW(window,
                        L"This creates a permanent plaintext copy. Removing the USB will not protect "
                        L"that copy. Continue?",
                        L"Restore file", MB_YESNO | MB_DEFBUTTON2) != IDYES)
            return;
        auto dest = choose(true, false);
        if (!dest.empty())
        {
            vault.restore(dest);
            message(L"RESTORED    /    Plaintext copy is outside the vault.");
        }
        return;
    }
    lockNow();
    if (id == 1)
    {
        scan();
        return;
    }
    auto root = selected();
    if (id == 2)
    {
        auto warning = L"Create VESTIGE-KEY.v1 on " + root +
                       L" ? Keep this drive safe. Loss or reformatting may prevent recovery. Use a "
                       L"spare USB, never evidence media.";
        if (MessageBoxW(window, warning.c_str(), L"Register key", MB_YESNO | MB_DEFBUTTON2) == IDYES)
        {
            UsbKey(root).enroll();
            message(L"REGISTERED    /    USB key created and verified.");
        }
    }
    else if (id == 3)
    {
        auto src = choose(false, false);
        if (src.empty())
            return;
        auto dest = choose(true, true);
        if (dest.empty())
            return;
        CaseVault::seal(root, src, dest);
        message(L"SEALED    /    Verified encrypted copy. Original remains readable.");
    }
    else if (id == 4)
    {
        auto src = choose(false, true);
        if (src.empty())
            return;
        vault.open(root, src);
        preparePreview();
    }
}
HWND control(const wchar_t *type, const wchar_t *label, int id, int x, int y, int width, int height,
             DWORD style, HFONT font)
{
    HWND h = CreateWindowW(type, label, WS_CHILD | WS_VISIBLE | style, x, y, width, height, window,
                           (HMENU)(INT_PTR)id, nullptr, nullptr);
    SendMessageW(h, WM_SETFONT, (WPARAM)font, TRUE);
    return h;
}
HWND button(int id, const wchar_t *s, int x, int y, int w)
{
    return control(L"BUTTON", s, id, x, y, w, 38, BS_OWNERDRAW | WS_TABSTOP, normal);
}
void label(HDC dc, int x, int y, const wchar_t *s, HFONT font, COLORREF color)
{
    SelectObject(dc, font);
    SetTextColor(dc, color);
    TextOutW(dc, x, y, s, int(wcslen(s)));
}
LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m)
    {
    case WM_COMMAND:
        if (LOWORD(w) >= 1 && LOWORD(w) <= 6 && HIWORD(w) == BN_CLICKED)
        {
            try
            {
                command(LOWORD(w));
            }
            catch (const std::exception &e)
            {
                lockNow();
                MessageBoxA(h, e.what(), "FINDCRIME", MB_ICONWARNING);
            }
        }
        else if (LOWORD(w) == 10 && HIWORD(w) == CBN_SELCHANGE)
            lockNow();
        return 0;
    case WM_TIMER:
        if (vault.active() && !vault.present())
            lockNow();
        return 0;
    case WM_DEVICECHANGE:
        if (w == DBT_DEVICEREMOVECOMPLETE && vault.active())
            lockNow();
        return TRUE;
    case WM_WTSSESSION_CHANGE:
        if (w == WTS_SESSION_LOCK || w == WTS_SESSION_LOGOFF || w == WTS_CONSOLE_DISCONNECT ||
            w == WTS_REMOTE_DISCONNECT)
            lockNow();
        return 0;
    case WM_POWERBROADCAST:
        if (w == PBT_APMSUSPEND || w == PBT_APMRESUMEAUTOMATIC)
            lockNow();
        return TRUE;
    case WM_QUERYENDSESSION:
        lockNow();
        return TRUE;
    case WM_MOUSEWHEEL:
        if (vault.active())
        {
            scrollLine = std::max(0, scrollLine + (GET_WHEEL_DELTA_WPARAM(w) > 0 ? -3 : 3));
            InvalidateRect(h, nullptr, TRUE);
        }
        return 0;
    case WM_CTLCOLORSTATIC:
        SetTextColor((HDC)w, gold);
        SetBkColor((HDC)w, RGB(14, 17, 20));
        return (LRESULT)bg;
    case WM_DRAWITEM: {
        auto item = (DRAWITEMSTRUCT *)l;
        bool highlighted = item->CtlID == 4 || (item->itemState & ODS_SELECTED);
        HBRUSH brush = CreateSolidBrush(highlighted ? gold : RGB(37, 44, 49));
        FillRect(item->hDC, &item->rcItem, brush);
        DeleteObject(brush);
        SetBkMode(item->hDC, TRANSPARENT);
        SetTextColor(item->hDC, (item->itemState & ODS_DISABLED) ? RGB(116, 125, 130)
                                : highlighted                    ? RGB(15, 17, 19)
                                                                 : text);
        wchar_t s[64];
        GetWindowTextW(item->hwndItem, s, 64);
        DrawTextW(item->hDC, s, -1, &item->rcItem, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
        if (item->itemState & ODS_FOCUS)
            DrawFocusRect(item->hDC, &item->rcItem);
        return TRUE;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        SetBkMode(dc, TRANSPARENT);
        label(dc, 28, 22, L"F I N D C R I M E", title, gold);
        label(dc, 250, 31, L"CASE SECURITY    /    USB VAULT     +     WINDOWS", mono, text);
        label(dc, 28, 86, L"01   KEY DRIVE", mono, gold);
        label(dc, 248, 86, L"02   CASE FILES", mono, gold);
        RECT r{248, 161, 798, 450};
        FillRect(dc, &r, panel);
        label(dc, 28, 226, L"03   SESSION", mono, gold);
        if (!vault.active())
        {
            label(dc, 276, 214, L"VAULT LOCKED", title, text);
            label(dc, 276, 272, L"Register a USB once, then seal a case report.", normal, text);
            label(dc, 276, 302, L"Open its .vst copy to review it here.", normal, text);
            label(dc, 276, 352, L"Removing the key closes this view.", normal, gold);
        }
        else
        {
            SelectObject(dc, mono);
            SetTextColor(dc, text);
            RECT box{264, 176, 781, 435}, measure = box;
            UINT flags = DT_WORDBREAK | DT_NOPREFIX | DT_EDITCONTROL;
            int height = DrawTextW(dc, preview.c_str(), -1, &measure, flags | DT_CALCRECT);
            scrollLine = std::min(scrollLine, std::max(0, (height - 259 + 17) / 18));
            SaveDC(dc);
            IntersectClipRect(dc, 264, 176, 781, 435);
            box.top -= scrollLine * 18;
            box.bottom += 18;
            DrawTextW(dc, preview.c_str(), -1, &box, flags);
            RestoreDC(dc, -1);
        }
        label(dc, 28, 388, L"READ ONLY / 16 MiB", mono, text);
        label(dc, 28, 416, L"Windows user + USB", mono, text);
        label(dc, 28, 520, L"Original files and restored copies remain outside the vault.", normal,
              text);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_CLOSE:
        lockNow();
        ShowWindow(h, SW_HIDE);
        return 0;
    case WM_DESTROY:
        vault.lock();
        WTSUnRegisterSessionNotification(h);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
} // namespace
void showVault(HWND owner)
{
    if (window && IsWindow(window))
    {
        ShowWindow(window, SW_RESTORE);
        SetForegroundWindow(window);
        return;
    }
    auto app = GetModuleHandleW(nullptr);
    SetErrorMode(SEM_FAILCRITICALERRORS);
    WNDCLASSW wc{};
    wc.hInstance = app;
    wc.lpfnWndProc = proc;
    wc.lpszClassName = L"FindCrimeVault";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = bg;
    RegisterClassW(&wc);
    auto font = [](int n, const wchar_t *face) {
        return CreateFontW(-n, 0, 0, 0, 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, face);
    };
    normal = font(17, L"Segoe UI");
    mono = font(15, L"Consolas");
    title = font(28, L"Segoe UI Semibold");
    window = CreateWindowW(wc.lpszClassName, L"FINDCRIME   /   USB Vault",
                           WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN, CW_USEDEFAULT,
                           CW_USEDEFAULT, 846, 610, owner, nullptr, app, nullptr);
    if (!window)
        throw std::runtime_error("Unable to open vault.");
    drive = control(L"COMBOBOX", L"", 10, 28, 115, 82, 190, CBS_DROPDOWNLIST | WS_TABSTOP, normal);
    button(1, L"Refresh", 118, 110, 94);
    button(2, L"Register key", 28, 160, 184);
    button(3, L"Seal a copy", 248, 110, 262);
    button(4, L"Open vault", 520, 110, 278);
    restore = button(5, L"Restore copy", 28, 256, 184);
    lockButton = button(6, L"Lock now", 28, 306, 184);
    status = control(L"STATIC", L"", 11, 28, 477, 770, 30, 0, mono);
    if (!WTSRegisterSessionNotification(window, NOTIFY_FOR_THIS_SESSION) ||
        !SetTimer(window, 1, 700, nullptr))
    {
        MessageBoxW(window, L"Session monitoring unavailable. Try again after signing in.", L"FINDCRIME",
                    MB_ICONERROR);
        DestroyWindow(window);
        window = nullptr;
        return;
    }
    lockNow();
    scan();
    ShowWindow(window, SW_SHOW);
}
