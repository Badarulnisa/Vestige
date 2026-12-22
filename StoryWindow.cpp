#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <memory>
#include "Screen.hpp"
void showVault(HWND);
namespace
{
HWND story = nullptr, toolsWindow = nullptr;
std::unique_ptr<ledger::Screen> ui;
int cw = 10, ch = 22, hover = -1;
bool firstWindow = false;
COLORREF rgb(int n)
{
    return RGB((n >> 16) & 255, (n >> 8) & 255, n & 255);
}
void draw(HWND h)
{
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(h, &ps);
    RECT r{};
    GetClientRect(h, &r);
    int width = int(r.right), height = int(r.bottom);
    if (width < 1 || height < 1)
    {
        EndPaint(h, &ps);
        return;
    }
    // Fit the cell grid before painting. Use one back buffer, even on resize.
    cw = std::clamp(width / 100, 8, 13);
    ch = std::clamp(height / 31, 17, 28);
    ui->draw(width / cw, height / ch);
    HDC mem = CreateCompatibleDC(dc);
    auto bmp = CreateCompatibleBitmap(dc, width, height);
    auto oldBmp = SelectObject(mem, bmp);
    auto make = [](const wchar_t *name, int size, int weight, int width) {
        return CreateFontW(-size, width, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY,
                           0, name);
    };
    HFONT mono = make(L"Consolas", ch - 4, 400, cw - 1), bold = make(L"Consolas", ch - 4, 700, cw - 1);
    HFONT heading = make(L"Segoe UI", int(ch * 1.27), 700, 0);
    auto original = SelectObject(mem, mono);
    SetBkMode(mem, TRANSPARENT);
    auto fill = [&](RECT box, int col) {
        SetDCBrushColor(mem, rgb(col));
        FillRect(mem, &box, (HBRUSH)GetStockObject(DC_BRUSH));
    };
    fill(r, ledger::ink::black);
    for (auto &p : ui->paint)
    {
        auto a = p.box;
        RECT box{a.x * cw, a.y * ch, (a.x + a.w) * cw, (a.y + a.h) * ch};
        bool title = p.text == ui->page.title && p.strong;
        fill(box, p.bg);
        if (p.text.empty())
            continue;
        if (title)
        {
            box.top -= ch / 3;
            box.bottom += ch / 3;
        }
        SelectObject(mem, title ? heading : p.strong ? bold : mono);
        SetTextColor(mem, rgb(p.fg));
        std::wstring text(p.text.begin(), p.text.end());
        DrawTextW(mem, text.c_str(), int(text.size()), &box,
                  DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
    }
    for (auto &t : ui->targets)
        if (t.index == hover && hover >= 0)
        {
            auto a = t.box;
            RECT b{a.x * cw, a.y * ch, (a.x + a.w) * cw, (a.y + a.h) * ch};
            SetDCBrushColor(mem, rgb(ledger::ink::green));
            FrameRect(mem, &b, (HBRUSH)GetStockObject(DC_BRUSH));
        }
    BitBlt(dc, 0, 0, width, height, mem, 0, 0, SRCCOPY);
    SelectObject(mem, original);
    SelectObject(mem, oldBmp);
    DeleteObject(mono);
    DeleteObject(bold);
    DeleteObject(heading);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(h, &ps);
}
void respond(HWND h, ledger::Desk::Exit result)
{
    hover = -1;
    if (result == ledger::Desk::vault)
    {
        showVault(h);
        return;
    }
    if (result == ledger::Desk::classic)
    {
        ShowWindow(toolsWindow, SW_SHOW);
        SetForegroundWindow(toolsWindow);
        DestroyWindow(h);
        return;
    }
    if (result == ledger::Desk::quit)
    {
        SendMessageW(h, WM_CLOSE, 0, 0);
        return;
    }
    InvalidateRect(h, nullptr, FALSE);
}
LRESULT CALLBACK procedure(HWND h, UINT m, WPARAM w, LPARAM l)
{
    try
    {
        switch (m)
        {
        case WM_GETMINMAXINFO: {
            auto size = (MINMAXINFO *)l;
            size->ptMinTrackSize = {650, 450};
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_SIZE:
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_PAINT:
            draw(h);
            return 0;
        case WM_MOUSEMOVE: {
            int i = ui->hit(GET_X_LPARAM(l) / cw, GET_Y_LPARAM(l) / ch);
            if (i != -1)
                SetCursor(LoadCursor(nullptr, IDC_HAND));
            if (i != hover)
            {
                hover = i;
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            respond(h, ui->click(GET_X_LPARAM(l) / cw, GET_Y_LPARAM(l) / ch));
            return 0;
        case WM_MOUSEWHEEL: {
            POINT pos{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            ScreenToClient(h, &pos);
            int d = GET_WHEEL_DELTA_WPARAM(w) > 0 ? -1 : 1;
            if (pos.x >= ui->divider * cw)
                ui->move(d);
            else
                ui->shift(3 * d);
            respond(h, ledger::Desk::stay);
            return 0;
        }
        case WM_KEYDOWN: {
            auto result = ledger::Desk::stay;
            switch (w)
            {
            case VK_UP:
            case VK_LEFT:
                ui->move(-1);
                break;
            case VK_TAB:
            case VK_DOWN:
            case VK_RIGHT:
                ui->move(1);
                break;
            case VK_PRIOR:
                ui->shift(-ui->step);
                break;
            case VK_NEXT:
                ui->shift(ui->step);
                break;
            case VK_RETURN:
                if (!(l & (1L << 30)))
                    result = ui->go();
                break;
            case VK_ESCAPE:
                if (!(l & (1L << 30)))
                    result = ui->go("back");
                break;
            default:
                return DefWindowProcW(h, m, w, l);
            }
            respond(h, result);
            return 0;
        }
        case WM_CHAR:
            if (w == 8 || (w >= 32 && w < 127))
            {
                ui->type(int(w));
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_CLOSE: {
            bool exitGame = firstWindow;
            DestroyWindow(h);
            if (exitGame)
                DestroyWindow(toolsWindow);
            else
                SetForegroundWindow(toolsWindow);
            return 0;
        }
        case WM_DESTROY:
            ui.reset();
            story = nullptr;
            return 0;
        }
    }
    catch (const std::exception &e)
    {
        MessageBoxA(h, e.what(), "FindCrime", MB_ICONWARNING);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
} // namespace
bool isCampaign(HWND h)
{
    return story && story == h;
}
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
    wc.lpszClassName = L"FindCrimeLedger";
    RegisterClassW(&wc);
    toolsWindow = owner;
    firstWindow = !IsWindowVisible(owner);
    ui = std::make_unique<ledger::Screen>(ledger::Session::home(), true);
    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int ww = std::min(1160, int(work.right - work.left)),
        hh = std::min(755, int(work.bottom - work.top));
    story = CreateWindowW(wc.lpszClassName, L"FINDCRIME    /    The Black Ledger", WS_OVERLAPPEDWINDOW,
                          work.left + (work.right - work.left - ww) / 2,
                          work.top + (work.bottom - work.top - hh) / 2, ww, hh,
                          firstWindow ? nullptr : owner, nullptr, wc.hInstance, nullptr);
    if (!story)
    {
        ShowWindow(owner, SW_SHOW);
        MessageBoxW(owner, L"Cannot open story window.", L"FindCrime", MB_ICONWARNING);
        return;
    }
    ShowWindow(story, SW_SHOW);
    UpdateWindow(story);
}
