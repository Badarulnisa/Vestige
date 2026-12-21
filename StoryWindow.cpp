#define UNICODE
#define NOMINMAX
#include <windows.h>
#include "Session.hpp"
void showVault(HWND);
namespace
{
HWND story = nullptr, output, input, sendButton, vaultButton;
HFONT font;
WNDPROC original;
ledger::Session session(ledger::Session::home());
void refresh()
{
    auto text = session.screen();
    std::string lines;
    for (char c : text)
    {
        if (c == '\n')
            lines += '\r';
        lines += c;
    }
    std::wstring w(lines.size() + 1, 0);
    MultiByteToWideChar(CP_UTF8, 0, lines.c_str(), -1, w.data(), int(w.size()));
    SetWindowTextW(output, w.c_str());
    SendMessageW(output, EM_SETSEL, 0, 0);
    SendMessageW(output, EM_SCROLLCARET, 0, 0);
    SetWindowTextW(input, L"");
    SetFocus(input);
}
LRESULT CALLBACK key(HWND h, UINT m, WPARAM w, LPARAM l)
{
    if (m == WM_CHAR && w == VK_RETURN)
    {
        SendMessageW(story, WM_COMMAND, 201, 0);
        return 0;
    }
    return CallWindowProcW(original, h, m, w, l);
}
LRESULT CALLBACK procedure(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m)
    {
    case WM_CREATE: {
        story = h;
        font = CreateFontW(-17, 0, 0, 0, 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0,
                           L"Consolas");
        auto add = [&](const wchar_t *kind, const wchar_t *label, int id, DWORD style) {
            HWND handle = CreateWindowW(kind, label, WS_CHILD | WS_VISIBLE | style, 0, 0, 1, 1, h,
                                        (HMENU)(INT_PTR)id, nullptr, nullptr);
            SendMessageW(handle, WM_SETFONT, (WPARAM)font, TRUE);
            return handle;
        };
        output = add(L"EDIT", L"", 200, ES_MULTILINE | ES_READONLY | WS_VSCROLL | ES_AUTOVSCROLL);
        input = add(L"EDIT", L"", 203, ES_AUTOHSCROLL | WS_BORDER);
        SendMessageW(input, EM_SETLIMITTEXT, 500, 0);
        original = (WNDPROC)SetWindowLongPtrW(input, GWLP_WNDPROC, (LONG_PTR)key);
        sendButton = add(L"BUTTON", L"Enter", 201, BS_PUSHBUTTON);
        vaultButton = add(L"BUTTON", L"USB Vault", 202, BS_PUSHBUTTON);
        refresh();
        return 0;
    }
    case WM_SIZE: {
        if (w == SIZE_MINIMIZED)
            return 0;
        int x = LOWORD(l), y = HIWORD(l);
        MoveWindow(output, 16, 15, x - 32, y - 82, TRUE);
        MoveWindow(input, 16, y - 49, x - 258, 32, TRUE);
        MoveWindow(sendButton, x - 232, y - 49, 92, 32, TRUE);
        MoveWindow(vaultButton, x - 131, y - 49, 115, 32, TRUE);
        return 0;
    }
    case WM_GETMINMAXINFO:
        ((MINMAXINFO *)l)->ptMinTrackSize = {540, 400};
        return 0;
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT: {
        auto dc = (HDC)w;
        SetTextColor(dc, m == WM_CTLCOLOREDIT ? RGB(255, 192, 99) : RGB(209, 225, 225));
        SetBkColor(dc, RGB(18, 24, 29));
        SetDCBrushColor(dc, RGB(18, 24, 29));
        return (LRESULT)GetStockObject(DC_BRUSH);
    }
    case WM_COMMAND:
        if (LOWORD(w) == 201)
        {
            wchar_t data[512]{};
            GetWindowTextW(input, data, 512);
            char buf[2048]{};
            WideCharToMultiByte(CP_UTF8, 0, data, -1, buf, sizeof buf, nullptr, nullptr);
            if (!session.submit(buf))
                DestroyWindow(h);
            else
                refresh();
            return 0;
        }
        if (LOWORD(w) == 202)
        {
            showVault(GetWindow(h, GW_OWNER));
            return 0;
        }
        break;
    case WM_DESTROY:
        DeleteObject(font);
        story = nullptr;
        session = ledger::Session(ledger::Session::home());
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
} // namespace
void showCampaign(HWND owner)
{
    if (story)
    {
        ShowWindow(story, SW_RESTORE);
        SetForegroundWindow(story);
        return;
    }
    WNDCLASSW wc{};
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpfnWndProc = procedure;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = L"FindCrimeLedger";
    RegisterClassW(&wc);
    HWND h = CreateWindowW(wc.lpszClassName,
                           L"FINDCRIME    /    Story campaign    /    Type a command and press Enter",
                           WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT, 915, 630,
                           owner, nullptr, wc.hInstance, nullptr);
    if (!h)
        throw std::runtime_error("Cannot open story window.");
    ShowWindow(h, SW_SHOW);
    SetFocus(input);
}
