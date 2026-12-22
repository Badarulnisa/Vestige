#pragma once
#include "Desk.hpp"
namespace ledger
{
namespace ink
{
constexpr int black = 0x090f16, panel = 0x101b25, edge = 0x253847, dim = 0x94aebe, white = 0xe1eced,
              amber = 0xffbd61, green = 0x63debe, dark = 0x0c171c, action = 0x1b2b38, red = 0xff977b;
}
struct Rect
{
    int x, y, w, h;
    bool contains(int a, int b) const
    {
        return a >= x && b >= y && a < x + w && b < y + h;
    }
};
struct Paint
{
    Rect box;
    int bg, fg;
    string text;
    bool strong;
};
struct Target
{
    Rect box;
    int index;
};
inline string printable(string s)
{
    for (char &ch : s)
        if ((unsigned char)ch < 32 || (unsigned char)ch >= 127)
            ch = '?';
    return s;
}
inline std::vector<string> lines(const string &text, int limit)
{
    std::vector<string> result;
    std::istringstream in(text);
    string line;
    size_t width = std::max(1, limit);
    while (std::getline(in, line))
    {
        while (line.size() > width)
        {
            size_t end = line.rfind(' ', width);
            if (end == 0 || end == string::npos)
                end = width;
            result.push_back(line.substr(0, end));
            line.erase(0, end);
            while (!line.empty() && line[0] == ' ')
                line.erase(0, 1);
        }
        result.push_back(line);
    }
    return result;
}
// Layout uses character cells. The native window draws the same frame in pixels.
class Screen
{
  public:
    Desk desk;
    Page page;
    int focus = 0, scroll = 0, top = 0, limit = 0, step = 1, width = 0, height = 0, divider = 0;
    string input;
    std::vector<Paint> paint;
    std::vector<Target> targets;
    explicit Screen(fs::path folder, bool win = false) : desk(std::move(folder), win), page(desk.page())
    {
    }
    void move(int delta)
    {
        int n = int(page.buttons.size());
        focus = (focus + delta + n) % n;
    }
    void shift(int amount)
    {
        scroll = std::clamp(scroll + amount, 0, limit);
    }
    void type(int c)
    {
        if (!page.typing)
            return;
        if (c == 8)
        {
            if (!input.empty())
                input.pop_back();
        }
        else if (c >= 32 && c < 127 && input.size() < 320)
        {
            input += char(c);
            focus = 0;
        }
    }
    Desk::Exit go(string key = "")
    {
        if (key.empty())
            key = page.buttons.at(focus).key;
        auto result = desk.act(key, input);
        if (result != Desk::stay)
            return result;
        page = desk.page();
        focus = top = scroll = 0;
        if (key != "hint")
            input.clear();
        return Desk::stay;
    }
    int hit(int x, int y) const
    {
        for (auto &t : targets)
            if (t.box.contains(x, y))
                return t.index;
        return -1;
    }
    Desk::Exit click(int x, int y)
    {
        int i = hit(x, y);
        if (i == -2)
            return go("back");
        if (i == -3)
        {
            shift(-step);
            return Desk::stay;
        }
        if (i == -4)
        {
            shift(step);
            return Desk::stay;
        }
        if (i < 0)
            return Desk::stay;
        focus = i;
        return go();
    }
    void draw(int w, int h)
    {
        using namespace ink;
        paint.clear();
        targets.clear();
        width = w;
        height = h;
        auto fill = [&](int x, int y, int a, int b, int color) {
            if (a > 0 && b > 0)
                paint.push_back({{x, y, a, b}, color, 0, {}, false});
        };
        auto put = [&](int x, int y, int a, string s, int fg, int bg, bool strong = false) {
            if (y < 0 || y >= h || a <= 0 || x >= w || x < 0)
                return;
            a = std::min(a, w - x);
            if (int(s.size()) > a)
                s = s.substr(0, std::max(0, a - 2)) + "..";
            paint.push_back({{x, y, a, 1}, bg, fg, printable(s.substr(0, a)), strong});
        };
        fill(0, 0, w, h, black);
        if (w < 68 || h < 20)
        {
            put(0, 0, w, "Enlarge to 68 columns x 20 rows or use --plain.", amber, black);
            return;
        }
        int rail = std::clamp(w / 3, 28, 45), side = w - rail;
        divider = side;
        int bodyW = side - 6;
        auto &g = desk.state();
        auto &p = g.progress();
        string status = "THE BLACK LEDGER    /    STORY CAMPAIGN";
        if (desk.active())
        {
            string s = g.status();
            status = s.substr(0, s.find('\n'));
            if (int(status.size()) > w - 23)
                status = "CH " + to_string(std::min(20, g.chapter() + 1)) + "/20   /   " +
                         to_string(std::bitset<6>(p.seen).count()) + " records   /   " +
                         (p.solved ? "Analyzed" : "Open");
        }
        fill(0, 0, w, 1, action);
        put(1, 0, 19, " F I N D C R I M E ", black, amber, true);
        put(22, 0, w - 23, status, white, action);
        auto goal = lines(page.objective, w - 6), tip = lines(page.tip, w - 6);
        int start = 2 + int(goal.size()), bottom = h - 2 - int(tip.size()), rows = bottom - start;
        for (int i = 0; i < int(goal.size()); i++)
            put(3, 1 + i, w - 6, goal[i], green, black, true);
        fill(1, start, side - 2, rows, panel);
        put(3, start, bodyW, page.tag, dim, panel);
        put(3, start + 2, bodyW, page.title, amber, panel, true);
        int textY = start + 4, end = bottom - (page.typing ? 2 : 0);
        auto body = lines(page.body, bodyW);
        // A skyline and lit windows on the title card, drawn without font-specific glyphs.
        if (!desk.active() && page.title == "The Black Ledger" && end - textY - int(body.size()) >= 5)
        {
            int roof = end - 1;
            for (int x = 3; x < side - 3; x += 4)
            {
                int floors = 1 + (x * 17 / 5) % 4;
                fill(x, roof - floors, std::min(3, side - 3 - x), floors, edge);
                for (int y = 1; y <= floors; y++)
                    if ((x * y) % 5 == 1)
                        fill(x, roof - y, 1, 1, x % 3 ? green : amber);
            }
            fill(3, roof, bodyW, 1, action);
            end -= 5;
        }
        // Wide layouts expose each item as a clickable tile as well as a menu entry.
        bool tiles = page.scene && bodyW >= 44 && end - textY >= 13;
        if (tiles)
        {
            auto c = g.current();
            int cardW = (bodyW - 2) / 3, cardH = std::min(9, (end - textY - 1) / 2);
            for (int i = 0; i < 6; ++i)
            {
                int x = 3 + (cardW + 1) * (i % 3), y = textY + (cardH + 1) * (i / 3);
                int bg = focus == i ? edge : action, col = p.has(i + 1) ? green
                                                           : focus == i ? amber
                                                                        : dim;
                fill(x, y, cardW, cardH, bg);
                fill(x, y, 1, cardH, col);
                int mid = x + cardW / 2;
                auto label = c.records[i].title;
                if (!g.chapter())
                {
                    static const char *titles[] = {"PC-04",        "Lobby camera", "USB history",
                                                   "Copy receipt", "Printer",      "Desk photo"};
                    label = titles[i];
                }
                if (cardH >= 6)
                {
                    int icon = g.chapter() ? 6 : i;
                    switch (icon)
                    {
                    case 0: // Terminal
                        fill(mid - 4, y + 1, 9, 2, black);
                        put(mid - 3, y + 1, 6, ">_", green, black);
                        fill(mid - 2, y + 3, 5, 1, col);
                        break;
                    case 1: // CCTV
                        fill(mid - 4, y + 1, 7, 2, col);
                        fill(mid + 3, y + 1, 2, 2, black);
                        fill(mid + 3, y + 1, 1, 1, red);
                        fill(mid - 2, y + 3, 2, 1, black);
                        break;
                    case 2: // Flash drive
                        fill(mid - 4, y + 1, 6, 2, col);
                        fill(mid + 2, y + 1, 3, 2, dim);
                        fill(mid + 3, y + 2, 1, 1, black);
                        fill(mid - 3, y + 1, 1, 1, black);
                        break;
                    case 3:
                        fill(mid - 3, y + 1, 7, 3, col);
                        fill(mid - 2, y + 2, 5, 1, bg);
                        break;
                    case 4:
                        fill(mid - 3, y + 1, 7, 1, white);
                        fill(mid - 4, y + 2, 9, 1, col);
                        fill(mid - 2, y + 3, 5, 1, dim);
                        break;
                    case 5:
                        fill(mid - 4, y + 1, 9, 3, black);
                        fill(mid - 3, y + 2, 5, 1, col);
                        fill(mid + 2, y + 1, 1, 1, amber);
                        break;
                    default:
                        fill(mid - 4, y + 1, 4, 1, col);
                        fill(mid - 4, y + 2, 9, 2, col);
                        put(mid - 2, y + 2, 4, "0" + to_string(i + 1), dark, col, true);
                    }
                }
                put(x + 1, y + cardH - 1, cardW - 1, label, focus == i ? amber : white, bg, true);
                targets.push_back({{x, y, cardW, cardH}, i});
            }
            body.clear();
        }
        int visible = std::max(1, end - textY);
        step = std::max(1, visible - 1);
        limit = std::max(0, int(body.size()) - visible);
        scroll = std::min(scroll, limit);
        for (int j = 0; j < visible && j + scroll < int(body.size()); j++)
        {
            auto &s = body[scroll + j];
            bool tag = s == "ZAIN" || s == "ON FILE" || s == "ZAIN'S NOTE" || s == "YOU SHOWED" ||
                       s == "THEORY" || s == "REVISED STATEMENT" || s.find("FOLLOW-UP") == 0 ||
                       s.find("PHONE /") == 0;
            int col = (s.find("Recheck") == 0 || s.find("Review required") == 0 ||
                       s.find("Storage error") == 0)
                          ? red
                      : tag ? green
                            : white;
            put(3, textY + j, bodyW, s, col, panel, tag);
        }
        if (limit)
        {
            fill(side - 2, textY, 1, visible, edge);
            fill(side - 2, textY + (visible - 1) * scroll / limit, 1, 1, green);
            put(side - 13, start + 2, 12,
                scroll == 0       ? "[ PgDn ]"
                : scroll >= limit ? "[ PgUp ]"
                                  : "[ Up / Dn ]",
                green, panel);
            targets.push_back({{side - 13, start + 2, 12, 1}, scroll >= limit ? -3 : -4});
            targets.push_back({{side - 2, textY, 1, visible / 2}, -3});
            targets.push_back({{side - 2, textY + visible / 2, 1, visible - visible / 2}, -4});
        }
        if (page.typing)
        {
            put(3, bottom - 2, bodyW,
                "> " + input.substr(input.size() > size_t(bodyW - 4) ? input.size() - (bodyW - 4) : 0) +
                    "_",
                black, green, true);
        }
        int n = int(page.buttons.size());
        auto label = [&](int i) { return lines(page.buttons[i].label, rail - 6); };
        int total = 0;
        for (int i = 0; i < n; i++)
            total += int(label(i).size());
        int gap = total + 2 * n <= rows - 2 ? 2 : total + n <= rows - 2 ? 1 : 0;
        int room = rows - 2;
        auto used = [&](int a, int b) {
            int t = 0;
            for (int i = a; i <= b; i++)
                t += int(label(i).size()) + (i == a ? 0 : gap);
            return t;
        };
        top = std::min(top, focus);
        while (top < focus && used(top, focus) > room)
            ++top;
        while (top && used(top - 1, focus) <= room)
            --top;
        fill(side, start, rail - 1, 1, action);
        put(side + 1, start, rail - 11, "ACTIONS", dim, action, true);
        put(w - 9, start, 8, to_string(focus + 1) + " / " + to_string(n), green, action);
        int y = start + 2;
        for (int i = top; i < n; i++)
        {
            auto labelRows = label(i);
            int count = int(labelRows.size());
            if (y + count > bottom)
                break;
            bool sel = i == focus;
            int bg = sel ? amber : action, fg = sel ? black : white;
            fill(side, y, rail - 1, count, bg);
            put(side + 1, y, 2, sel ? ">" : " ", fg, bg, true);
            for (int j = 0; j < count; j++)
                put(side + 3, y + j, rail - 5, labelRows[j], fg, bg, sel);
            targets.push_back({{side, y, rail - 1, count}, i});
            y += count + gap;
        }
        for (int i = 0; i < int(tip.size()); i++)
            put(3, bottom + 1 + i, w - 6, tip[i], green, black);
        fill(0, h - 1, w, 1, action);
        put(2, h - 1, w - 15,
            w < 88 ? "Up/Down   Enter   Click   PgUp/PgDn"
                   : "Up / Down   Select     Enter or click   Open     PgUp / PgDn   Read",
            dim, action);
        put(w - 12, h - 1, 12, desk.back() == "quit" ? " Esc  Exit" : " Esc  Back", white, edge, true);
        targets.push_back({{w - 12, h - 1, 12, 1}, -2});
    }
};
} // namespace ledger
