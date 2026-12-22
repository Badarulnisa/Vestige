#pragma once
#include "Screen.hpp"
#include <cstdio>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <poll.h>
#endif
namespace ledger
{
class Terminal
{
#ifdef _WIN32
    HANDLE in = GetStdHandle(STD_INPUT_HANDLE), out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD im = 0, om = 0;
#else
    termios original{};
    static int readByte(int timeout = -1)
    {
        pollfd p{STDIN_FILENO, POLLIN, 0};
        unsigned char c;
        return poll(&p, 1, timeout) > 0 && read(STDIN_FILENO, &c, 1) == 1 ? int(c) : -1;
    }
#endif
    bool enabled = false;
    static void writeFrame(const string &s)
    {
        std::cout << s << std::flush;
    }
    static string color(int rgb, bool fg)
    {
        return string("\033[") + (fg ? "38" : "48") + ";2;" + to_string(rgb >> 16) + ";" +
               to_string((rgb >> 8) & 255) + ";" + to_string(rgb & 255) + "m";
    }
    void display(Screen &ui)
    {
        int w = 80, h = 25;
#ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (GetConsoleScreenBufferInfo(out, &info))
        {
            auto r = info.srWindow;
            w = r.Right - r.Left + 1;
            h = r.Bottom - r.Top + 1;
        }
#else
        winsize size{};
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_col && size.ws_row)
        {
            w = size.ws_col;
            h = size.ws_row;
        }
#endif
        ui.draw(std::min(w, 180), std::min(h, 70));
        string s = "\033[0m";
        for (auto &run : ui.paint)
        {
            auto r = run.box;
            s += color(run.bg, false);
            if (!run.text.empty())
                s += color(run.fg, true);
            for (int y = 0; y < r.h; y++)
            {
                s += "\033[" + to_string(r.y + 1 + y) + ";" + to_string(r.x + 1) + "H" + run.text;
                s.append(r.w - run.text.size(), ' ');
            }
        }
        writeFrame(s);
    }

  public:
    Terminal()
    {
#ifdef _WIN32
        if (!GetConsoleMode(in, &im) || !GetConsoleMode(out, &om))
            return;
        if (!SetConsoleMode(out, om | ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
            return;
        if (!SetConsoleMode(in, (im | ENABLE_EXTENDED_FLAGS | ENABLE_WINDOW_INPUT | ENABLE_MOUSE_INPUT) &
                                    ~(ENABLE_QUICK_EDIT_MODE | ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT |
                                      ENABLE_PROCESSED_INPUT | ENABLE_VIRTUAL_TERMINAL_INPUT)))
        {
            SetConsoleMode(out, om);
            return;
        }
#else
        if (!isatty(0) || !isatty(1) || tcgetattr(0, &original))
            return;
        auto mode = original;
        mode.c_lflag &= ~(ICANON | ECHO | ISIG);
        mode.c_cc[VMIN] = 1;
        mode.c_cc[VTIME] = 0;
        if (tcsetattr(0, TCSANOW, &mode))
            return;
        writeFrame("\033[?1000h\033[?1006h");
#endif
        enabled = true;
        writeFrame("\033[?1049h\033[?25l\033[?7l\033[2J");
    }
    Terminal(const Terminal &) = delete;
    ~Terminal()
    {
        if (!enabled)
            return;
        writeFrame("\033[0m\033[?7h\033[?25h\033[?1049l");
#ifdef _WIN32
        SetConsoleMode(in, im);
        SetConsoleMode(out, om);
#else
        writeFrame("\033[?1000l\033[?1006l");
        tcsetattr(0, TCSANOW, &original);
#endif
    }
    bool ready() const
    {
        return enabled;
    }
    Desk::Exit play()
    {
        Screen ui(Session::home());
        bool redraw = true;
        while (true)
        {
            if (redraw)
                display(ui);
            redraw = false;
            int key = 0, x = -1, y = -1;
            enum
            {
                up = 300,
                down,
                pgup,
                pgdn,
                click,
                wheelup,
                wheeldown
            };
#ifdef _WIN32
            INPUT_RECORD e{};
            DWORD count = 0;
            if (!ReadConsoleInputW(in, &e, 1, &count))
                return Desk::quit;
            if (e.EventType == WINDOW_BUFFER_SIZE_EVENT)
            {
                redraw = true;
                continue;
            }
            if (e.EventType == MOUSE_EVENT)
            {
                auto &m = e.Event.MouseEvent;
                CONSOLE_SCREEN_BUFFER_INFO info{};
                GetConsoleScreenBufferInfo(out, &info);
                x = m.dwMousePosition.X - info.srWindow.Left;
                y = m.dwMousePosition.Y - info.srWindow.Top;
                if (m.dwEventFlags == MOUSE_WHEELED)
                    key = short(HIWORD(m.dwButtonState)) > 0 ? wheelup : wheeldown;
                else if (!m.dwEventFlags && (m.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED))
                    key = click;
                else
                    continue;
            }
            else if (e.EventType == KEY_EVENT && e.Event.KeyEvent.bKeyDown)
            {
                auto &k = e.Event.KeyEvent;
                switch (k.wVirtualKeyCode)
                {
                case VK_LEFT:
                case VK_UP:
                    key = up;
                    break;
                case VK_RIGHT:
                case VK_DOWN:
                    key = down;
                    break;
                case VK_PRIOR:
                    key = pgup;
                    break;
                case VK_NEXT:
                    key = pgdn;
                    break;
                default:
                    key = k.uChar.UnicodeChar <= 127 ? k.uChar.UnicodeChar : 0;
                }
            }
            else
                continue;
#else
            key = readByte(350);
            if (key < 0)
            {
                winsize now{};
                if (ioctl(1, TIOCGWINSZ, &now) || !isatty(0))
                    return Desk::quit;
                redraw = now.ws_row && now.ws_col &&
                         (ui.width != std::min(180, int(now.ws_col)) ||
                          ui.height != std::min(70, int(now.ws_row)));
                continue;
            }
            if (key == 27)
            {
                int c = readByte(45);
                if (c == '[' || c == 'O')
                {
                    string seq;
                    int v = 0;
                    while (seq.size() < 40 && (v = readByte(45)) >= 0)
                    {
                        seq += char(v);
                        if (v >= 64 && v <= 126)
                            break;
                    }
                    if (seq == "A" || seq == "D")
                        key = up;
                    else if (seq == "B" || seq == "C")
                        key = down;
                    else if (seq == "5~")
                        key = pgup;
                    else if (seq == "6~")
                        key = pgdn;
                    else
                    {
                        int b;
                        char state;
                        if (std::sscanf(seq.c_str(), "<%d;%d;%d%c", &b, &x, &y, &state) != 4 ||
                            state != 'M')
                            continue;
                        x--;
                        y--;
                        key = b == 64 ? wheelup : b == 65 ? wheeldown : b == 0 ? click : 0;
                    }
                }
            }
#endif
            auto result = Desk::stay;
            if (key == 3 || key == 4)
                return Desk::quit;
            if (ui.width < 68 || ui.height < 20)
            {
                if (key == 27)
                    return Desk::quit;
                continue;
            }
            if (key == up || key == down || key == 9)
                ui.move(key == up ? -1 : 1);
            else if (key == pgup || key == pgdn)
                ui.shift(key == pgup ? -ui.step : ui.step);
            else if (key == wheelup || key == wheeldown)
            {
                int dir = key == wheelup ? -1 : 1;
                if (x >= ui.divider)
                    ui.move(dir);
                else
                    ui.shift(dir * 3);
            }
            else if (key == click)
                result = ui.click(x, y);
            else if (key == 10 || key == 13)
                result = ui.go();
            else if (key == 27)
                result = ui.go("back");
            else if (key == 127 || key == 8)
                ui.type(8);
            else if (ui.page.typing)
                ui.type(key);
            else if (key == ' ')
                result = ui.go();
            else
                continue;
            if (result != Desk::stay)
                return result;
            redraw = true;
        }
    }
};
} // namespace ledger
