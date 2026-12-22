#define UNICODE
#define NOMINMAX
#include "Investigation.hpp"
#include "vault.hpp"
#include <commdlg.h>
#include <cwctype>
#include <functional>
void showVault(HWND);
void showCampaign(HWND);
bool isCampaign(HWND);
namespace
{
constexpr COLORREF bg = RGB(12, 15, 18), slate = RGB(18, 23, 27), edge = RGB(44, 53, 60),
                   ink = RGB(228, 231, 229), dim = RGB(155, 168, 177), gold = RGB(235, 176, 88),
                   pine = RGB(116, 202, 167), red = RGB(238, 136, 114), warm = RGB(46, 39, 29);
constexpr int W = 1160, H = 696;
Bytes utf8(const Text &s)
{
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0, nullptr, nullptr);
    Bytes bytes(n);
    WideCharToMultiByte(CP_UTF8, 0, s.data(), int(s.size()), (char *)bytes.data(), n, nullptr, nullptr);
    return bytes;
}
Text decode(const Bytes &b)
{
    int n =
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (char *)b.data(), int(b.size()), nullptr, 0);
    require(n > 0, "Invalid UTF-8 case file.");
    Text s(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, (char *)b.data(), int(b.size()), s.data(), n);
    return s;
}
struct Artifact
{
    Text name, hash, type, match, header, stamp;
    static Text hex(const BYTE *p, size_t count)
    {
        Text result;
        for (size_t i = 0; i < count; i++)
        {
            const wchar_t *d = L"0123456789abcdef";
            result += d[p[i] >> 4];
            result += d[p[i] & 15];
        }
        return result;
    }
    explicit Artifact(const Text &path)
    {
        auto data = readBytes(path, 50 * 1024 * 1024);
        name = path.substr(path.find_last_of(L"\\/") + 1);
        SYSTEMTIME t;
        GetLocalTime(&t);
        stamp = two(t.wHour) + L":" + two(t.wMinute) + L":" + two(t.wSecond);
        BCRYPT_ALG_HANDLE provider = nullptr;
        BYTE digest[32]{};
        require(BCryptOpenAlgorithmProvider(&provider, BCRYPT_SHA256_ALGORITHM, nullptr, 0) == 0,
                "SHA-256 unavailable.");
        BCRYPT_HASH_HANDLE hashObject = nullptr;
        auto status = BCryptCreateHash(provider, &hashObject, nullptr, 0, nullptr, 0, 0);
        if (status == 0 && !data.empty())
            status = BCryptHashData(hashObject, data.data(), ULONG(data.size()), 0);
        if (status == 0)
            status = BCryptFinishHash(hashObject, digest, 32, 0);
        if (hashObject)
            BCryptDestroyHash(hashObject);
        BCryptCloseAlgorithmProvider(provider, 0);
        require(status == 0, "Hash failed.");
        hash = hex(digest, 32);
        header = hex(data.data(), std::min<size_t>(12, data.size()));
        Text ext = name.substr(name.find_last_of(L'.') + 1);
        for (auto &c : ext)
            c = wchar_t(towlower(c));
        type = L"Unknown";
        match = L"Unclassified";
        struct Signature
        {
            Text magic, label, extensions;
        };
        for (auto s : std::vector<Signature>{{L"25504446", L"PDF", L" pdf "},
                                             {L"89504e470d0a1a0a", L"PNG", L" png "},
                                             {L"ffd8ff", L"JPEG", L" jpeg jpg "},
                                             {L"504b0304", L"ZIP container", L" zip docx xlsx pptx "},
                                             {L"4d5a", L"MZ", L" exe dll "},
                                             {L"47494638", L"GIF", L" gif "}})
        {
            if (header.find(s.magic) == 0)
            {
                type = s.label;
                match = s.extensions.find(L" " + ext + L" ") == Text::npos ? L"Extension mismatch"
                                                                           : L"Extension matches";
                break;
            }
        }
        type += L"    /    " + num(int(data.size())) + L" bytes";
    }
};
struct Target
{
    RECT bounds;
    int id;
};
class Workstation
{
    HWND win = nullptr, editor = nullptr;
    HDC dc = nullptr;
    HFONT editFont = nullptr;
    Investigation c;
    std::vector<Target> targets;
    std::vector<Artifact> files;
    std::vector<Text> audit;
    int page = 0, group = 0, record = 1, person = 0, position = 0, first = -1, hover = -1, index = -1;
    bool playing = false;
    Text feedback, profiles,
        scenario =
            L"CASE TITLE\r\n\r\nBRIEFING\r\n\r\nSUSPECTS AND ALIBIS\r\n\r\nEVIDENCE\r\n\r\nSOLUTION\r\n";
    const Text pages[12] = {L"Overview",      L"Crime scene",    L"Evidence locker", L"Interviews",
                            L"Link analysis", L"Timeline",       L"Case notes",      L"Submit verdict",
                            L"Case report",   L"File inspector", L"OSINT journal",   L"Case creator"};
    const Text zones[5] = {L"PC-04", L"USB drive", L"Cameras", L"East door", L"Cabinet"};
    const std::vector<int> records[5] = {{1, 3, 4, 5, 9}, {2, 7}, {6, 10, 8}, {0}, {7, 11}};

    void box(int x, int y, int w, int h, COLORREF fill, COLORREF border = 0)
    {
        RECT r{x, y, x + w, y + h};
        SetDCBrushColor(dc, fill);
        FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
        if (border)
        {
            SetDCBrushColor(dc, border);
            FrameRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
        }
    }
    void line(int x, int y, int a, int b, COLORREF color = edge, int width = 1)
    {
        auto pen = CreatePen(PS_SOLID, width, color);
        auto old = SelectObject(dc, pen);
        MoveToEx(dc, x, y, nullptr);
        LineTo(dc, a, b);
        SelectObject(dc, old);
        DeleteObject(pen);
    }
    void text(int x, int y, int width, const Text &s, int size = 16, COLORREF color = ink,
              bool code = false, int height = 0)
    {
        auto font = CreateFontW(-size, 0, 0, 0, size >= 22 ? 600 : 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                                CLEARTYPE_QUALITY, 0, code ? L"Consolas" : L"Segoe UI");
        auto old = SelectObject(dc, font);
        SetTextColor(dc, color);
        RECT r{x, y, x + width, y + (height ? height : size + 9)};
        DrawTextW(dc, s.c_str(), int(s.size()), &r,
                  DT_NOPREFIX | (height ? DT_WORDBREAK : DT_SINGLELINE | DT_END_ELLIPSIS));
        SelectObject(dc, old);
        DeleteObject(font);
    }
    void code(int x, int y, int w, Text s, COLORREF color = dim)
    {
        text(x, y, w, s, 14, color, true);
    }
    void hit(int x, int y, int w, int h, int id)
    {
        targets.push_back({{x, y, x + w, y + h}, id});
    }
    void button(int x, int y, int w, Text s, int id, bool active = false, int h = 36)
    {
        box(x, y, w, h, active ? warm : hover == id ? edge : slate, active || hover == id ? gold : edge);
        text(x + 11, y + (h - 21) / 2, w - 19, s, 15, active ? gold : ink);
        hit(x, y, w, h, id);
    }
    void panel(int x, int y, int w, int h, Text s)
    {
        box(x, y, w, h, slate, edge);
        code(x + 16, y + 13, w - 30, s);
        line(x, y + 42, x + w, y + 42);
    }
    void map(int x, int y)
    {
        box(x, y, 555, 275, RGB(15, 21, 25));
        for (int a = 10; a < 555; a += 18)
            for (int b = 9; b < 275; b += 18)
                box(x + a, y + b, 2, 2, edge);
        int old = SaveDC(dc);
        SetWindowOrgEx(dc, -x, -y, nullptr);
        const auto steel = RGB(84, 105, 115), glow = RGB(109, 162, 164);
        for (auto p : std::vector<std::array<int, 4>>{{45, 34, 508, 34},
                                                      {45, 34, 45, 238},
                                                      {45, 238, 508, 238},
                                                      {508, 34, 508, 108},
                                                      {508, 180, 508, 238},
                                                      {152, 34, 152, 138},
                                                      {152, 201, 152, 238}})
            line(p[0], p[1], p[2], p[3], steel, 4);
        line(508, 180, 453, 139, steel, 2);
        line(152, 138, 104, 166, steel, 2);
        for (int j = 0; j < 3; j++)
            box(58, 49 + j * 27, 60, 24, edge, steel);
        box(221, 81, 184, 92, edge, steel);
        box(252, 92, 95, 16, bg, glow);
        box(266, 123, 80, 24, slate, steel);
        for (int j = 0; j < 3; j++)
            line(273, 128 + j * 6, 338, 128 + j * 6, steel);
        box(366, 117, 12, 26, bg, gold);
        box(276, 185, 57, 36, edge, steel);
        box(272, 215, 65, 8, steel);
        box(409, 37, 32, 12, steel);
        line(423, 49, 332, 161, steel);
        line(423, 49, 461, 167, steel);
        code(60, 204, 80, L"STORAGE");
        code(168, 47, 220, L"04-A    /    FINANCE");
        code(397, 208, 105, L"EAST ENTRY");
        RestoreDC(dc, old);
        int px[] = {248, 389, 441, 507, 124}, py[] = {93, 144, 52, 125, 92};
        for (int i = 0; i < 5; i++)
        {
            int a = x + px[i], b = y + py[i];
            box(a - 15, b - 15, 31, 31, hover == 100 + i ? gold : warm, gold);
            code(a - 8, b - 8, 24, two(i + 1), hover == 100 + i ? bg : gold);
            hit(a - 18, b - 18, 36, 36, 100 + i);
        }
    }
    void overview()
    {
        Text names[] = {L"EVIDENCE", L"INTERVIEWS", L"INCIDENT TIME", L"CONTRADICTIONS"};
        Text values[] = {two(c.evidence().size()) + L" / 12", two(c.interviewCount()) + L" / 05",
                         L"02:34 AM", c.conflict() ? L"01" : L"00"};
        for (int i = 0; i < 4; i++)
        {
            int x = 216 + i * 231;
            box(x, 136, 230, 80, slate, edge);
            code(x + 16, 148, 200, names[i]);
            text(x + 16, 170, 200, values[i], 25, i == 3 ? gold : ink, true);
        }
        panel(216, 232, 557, 364, L"01    /    FLOOR PLAN                          LEVEL 04");
        map(217, 275);
        code(234, 563, 525, L"SELECT A NUMBERED LOCATION TO EXAMINE RECORDS", gold);
        panel(787, 232, 352, 364, L"02    /    WORKSTATION ACTIVITY");
        for (int i = 1; i <= 5; i++)
        {
            int y = 280 + (i - 1) * 52;
            auto &e = c.item(i);
            if (hover == 200 + i)
                box(790, y, 346, 50, edge);
            code(803, y + 13, 61, e.time().substr(3), gold);
            text(866, y + 9, 255, e.title());
            hit(790, y, 346, 50, 200 + i);
        }
        button(803, 546, 318, L"Reconstruct timeline    >", 15);
        text(218, 614, 906,
             c.conflict()
                 ? L"Conflict detected: compare Sara's interview with the 01:52 corridor footage."
                 : L"Who copied the acquisition archive? Establish presence, drive ownership and the "
                   L"transfer.",
             17, gold);
    }
    void detail(int x, int y, int w, int h)
    {
        auto &e = c.item(record);
        panel(x, y, w, h,
              L"EV-" + two(record + 1) + L"     /     " + e.source() + L"     /     " + L"DEC " +
                  e.time());
        text(x + 18, y + 58, w - 36, e.title(), 23);
        text(x + 18, y + 105, w - 36, e.analyze(), 16, dim, false, h - 161);
        if (!c.evidence().has(record))
            button(x + 18, y + h - 49, 193, L"+   Collect evidence", 301, true);
        else
            code(x + 18, y + h - 42, w - 36, L"COLLECTED    /    EVIDENCE LOCKER", pine);
    }
    void scene()
    {
        panel(216, 136, 557, 320, L"SCENE    /    SELECT A MARKER");
        map(217, 179);
        panel(786, 136, 352, 320, L"0" + num(group + 1) + L"    /    " + zones[group]);
        int y = 194;
        for (int i : records[group])
        {
            button(799, y, 326, (c.evidence().has(i) ? L"+  " : L"   ") + c.item(i).title(), 200 + i,
                   record == i, 40);
            y += 48;
        }
        box(216, 468, 922, 182, slate, edge);
        code(232, 482, 640,
             L"EV-" + two(record + 1) + L"    /    " + c.item(record).source() + L"    /    DEC " +
                 c.item(record).time(),
             gold);
        text(232, 516, 658, c.item(record).analyze(), 16, ink, false, 128);
        if (c.evidence().has(record))
            button(905, 517, 213, L"Collected    /    Locker", 12, true);
        else
            button(905, 517, 213, L"+   Collect evidence", 301, true);
    }
    void list(bool time)
    {
        auto ids = c.timeline();
        panel(216, 136, 433, 513,
              time ? L"DEC 2026    /    EVENT REPLAY" : L"COLLECTED    /    CHRONOLOGICAL");
        int y = 190;
        for (int i : ids)
        {
            button(229, y, 407, c.item(i).time() + L"    /    " + c.item(i).title(), 200 + i,
                   i == record, 32);
            y += 37;
        }
        detail(663, 136, 476, 416);
        if (time)
        {
            button(663, 570, 118, L"<   Back", 310);
            button(791, 570, 179, playing ? L"Pause" : L"Play sequence", 311, true);
            button(980, 570, 159, L"Next   >", 312);
        }
        else
            button(663, 570, 237, L"Examine more records   >", 11);
    }
    void interviews()
    {
        for (int i = 0; i < 5; i++)
        {
            int y = 137 + 98 * i;
            box(216, y, 334, 88, person == i ? warm : slate,
                person == i || hover == 400 + i ? gold : edge);
            code(231, y + 33, 42, two(i + 1), gold);
            text(271, y + 14, 200, c.people[i].name(), 19);
            text(271, y + 45, 219, c.people[i].role(), 15, dim);
            if (c.heard(i))
                code(495, y + 18, 47, L"LOG", pine);
            hit(216, y, 334, 88, 400 + i);
        }
        panel(566, 137, 573, 480, L"INTERVIEW ROOM    /    SUBJECT " + two(person + 1));
        const auto &p = c.people[person];
        text(590, 205, 510, p.name(), 29);
        code(590, 253, 490, p.role(), gold);
        if (c.heard(person))
        {
            text(590, 305, 507, p.statement(), 19, ink, false, 194);
            if (person == 1 && c.conflict())
                text(590, 509, 500, L"Conflict: CAM-03 places Sara inside at 01:52.", 17, red, false,
                     76);
        }
        else
            button(590, 329, 235, L"Begin interview    >", 405, true);
    }
    void board()
    {
        panel(216, 136, 922, 472,
              L"COLLECTED CONNECTIONS    /    AMBER                  YOUR HYPOTHESES    /    GREEN");
        for (int i = 230; i < 1130; i += 20)
            for (int j = 192; j < 594; j += 20)
                box(i, j, 2, 2, edge);
        int x[] = {345, 660, 1000, 395, 685, 985}, y[] = {272, 264, 272, 510, 510, 510};
        for (auto e : std::vector<std::array<int, 3>>{
                 {0, 1, 1}, {1, 3, 2}, {2, 3, 7}, {2, 5, 6}, {1, 4, 4}, {1, 2, 10}})
        {
            if (!c.evidence().has(e[2]))
                continue;
            int a = e[0], b = e[1];
            line(x[a], y[a], x[b], y[b], gold, 2);
            int u = (x[a] + x[b]) / 2, v = (y[a] + y[b]) / 2;
            box(u - 27, v - 11, 55, 22, bg);
            code(u - 20, v - 9, 52, L"EV-" + two(e[2] + 1), gold);
        }
        for (int i = 0; i < 6; i++)
            for (int j = i + 1; j < 6; j++)
                if (c.links.test(c.linkIndex(i, j)))
                    line(x[i], y[i] + 8, x[j], y[j] + 8, pine, 2);
        for (int i = 0; i < 6; i++)
            button(x[i] - 78, y[i] - 26, 156, c.nodes[i], 500 + i, first == i, 52);
        text(218, 619, 900,
             first < 0 ? L"Select two nodes to add or remove a hypothesis. Collect records to reveal "
                         L"documented links."
                       : L"Selected " + c.nodes[first] +
                             L". Choose a second node or click the same one to cancel.",
             16, gold);
    }
    void verdict()
    {
        panel(216, 136, 338, 514, L"01    /    SELECT A SUSPECT");
        for (int i = 0; i < 5; i++)
            button(230, 194 + 49 * i, 309, c.people[i].name(), 600 + i, c.selection() == i, 42);
        button(230, 454, 309, c.complete() ? L"View report" : L"Submit accusation    >", 605, true);
        text(232, 512, 302,
             feedback.empty() ? L"Select exhibits showing who was present, who held the drive and which "
                                L"transfer completed."
                              : feedback,
             16, c.complete() ? pine : gold, false, 125);
        panel(568, 136, 570, 514, L"02    /    CITE COLLECTED EXHIBITS");
        int y = 191;
        for (int i : c.timeline())
        {
            button(583, y, 540,
                   Text(c.cited(i) ? L"[+]  " : L"[   ]  ") + L"EV-" + two(i + 1) + L"    /    " +
                       c.item(i).title(),
                   700 + i, c.cited(i), 32);
            y += 37;
        }
    }
    void inspector()
    {
        button(216, 137, 195, L"+   Inspect local file", 803, true);
        button(423, 137, 215, L"Compare with original", 804);
        button(650, 137, 199, L"Activity log", 805);
        button(860, 137, 278, L"Export inspection report", 806);
        panel(216, 190, 922, 459, L"SHA-256    /    LOCAL FILES ONLY    /    50 MiB MAX");
        if (index < 0)
        {
            text(245, 280, 848,
                 L"Select a file to examine its header and SHA-256 fingerprint. Files stay on this PC.",
                 19, dim, false, 97);
            return;
        }
        auto &f = files[index];
        text(238, 249, 867, f.name, 23);
        code(240, 296, 850, f.type + L"    /    " + f.match, gold);
        code(240, 340, 840, L"HEADER    " + f.header);
        code(240, 389, 840, L"SHA-256", pine);
        text(240, 415, 855, f.hash, 18, ink, true);
        text(240, 465, 852, feedback, 16, gold, false, 62);
        button(238, 575, 128, L"<   Previous", 807);
        button(375, 575, 128, L"Next   >", 808);
        code(524, 584, 580,
             L"FILE " + num(index + 1) + L" / " + num(int(files.size())) + L"      IMPORTED  " +
                 f.stamp);
    }
    void draw()
    {
        box(0, 0, W, H, bg);
        box(0, 0, W, 62, slate);
        box(0, 62, 194, H - 62, slate);
        line(0, 61, W, 61);
        line(194, 61, 194, H);
        line(18, 19, 32, 43, gold, 3);
        line(32, 43, 46, 19, gold, 3);
        line(27, 19, 32, 28, gold, 3);
        line(32, 28, 37, 19, gold, 3);
        text(57, 17, 139, L"F I N D C R I M E", 20);
        code(217, 23, 410,
             page == 9 || page == 10 ? L"INVESTIGATION   /   LOCAL WORKSPACE"
                                     : L"TRAINING   /   NEXORA TECHNOLOGIES",
             pine);
        button(516,13,157,L"Story campaign",815,true);
        button(686, 13, 132, L"Save case", 801);
        button(828, 13, 132, L"Load case", 802);
        button(970, 13, 168, L"USB Vault    >", 800, true);
        code(18, 82, 165, L"CASE    /    001", gold);
        for (int i = 0; i < 12; i++)
        {
            int y = 116 + 39 * i + (i >= 9 ? 31 : 0);
            if (i == 9)
                code(18, y - 25, 157, L"TOOLS");
            if (i == page || hover == 10 + i)
                box(0, y, 194, 37, i == page ? warm : edge);
            if (i == page)
                box(0, y, 3, 37, gold);
            code(17, y + 10, 27, two(i + 1), i == page ? gold : dim);
            text(47, y + 7, 144, pages[i], 16, i == page ? gold : ink);
            hit(0, y, 194, 37, 10 + i);
        }
        text(216, 78, 663, page == 0 ? L"The Midnight Breach" : pages[page], 29);
        code(873, 90, 265,
             page == 9 || page == 10 ? L"LOCAL   /   SESSION ONLY"
             : c.complete()          ? L"CASE CLOSED    /    " + c.rank()
                                     : L"17 DEC 2026    /    ACTIVE CASE",
             gold);
        switch (page)
        {
        case 0:
            overview();
            break;
        case 1:
            scene();
            break;
        case 2:
        case 5:
            list(page == 5);
            break;
        case 3:
            interviews();
            break;
        case 4:
            board();
            break;
        case 7:
            verdict();
            break;
        case 9:
            inspector();
            break;
        default:
            button(216, 137, 237, L"Export plain text    >", 809, true);
            if (page == 10)
            {
                button(464, 137, 188, L"Find shared groups", 810);
                code(664, 146, 470, L"One per line: Name | Organization | Source | Notes");
            }
            else
                code(470, 146, 650,
                     page == 6   ? L"Included in case saves and reports."
                     : page == 8 ? L"Read-only report. Export to seal it in USB Vault."
                                 : L"Draft editor. Export before exiting. Not included in case saves.");
            box(216, 188, 922, 461, slate, edge);
        }
        line(194, 663, W, 663);
        code(216, 671, 710,
             L"FINDCRIME   /   NATIVE C++17     +     " + num(c.evidence().size()) +
                 L" EXHIBITS     +     " + num(c.interviewCount()) + L" INTERVIEWS");
        code(970, 671, 176, L"OFFLINE    /    x64", pine);
    }
    Text dialog(bool save, bool state = false)
    {
        wchar_t path[1024]{};
        OPENFILENAMEW f{};
        f.lStructSize = sizeof(f);
        f.hwndOwner = win;
        f.lpstrFile = path;
        f.nMaxFile = 1024;
        f.lpstrFilter = state  ? L"FINDCRIME case\0*.vcase\0\0"
                        : save ? L"Text report\0*.txt\0\0"
                               : L"All files\0*.*\0\0";
        f.lpstrDefExt = state ? L"vcase" : save ? L"txt" : nullptr;
        f.lpstrTitle = save ? L"Save under a NEW name (existing files are protected)" : L"Select a file";
        f.Flags = OFN_NOCHANGEDIR | OFN_EXPLORER | OFN_PATHMUSTEXIST | (save ? 0 : OFN_FILEMUSTEXIST);
        return (save ? GetSaveFileNameW(&f) : GetOpenFileNameW(&f)) ? Text(path) : Text();
    }
    void info(const Text &msg)
    {
        MessageBoxW(win, msg.c_str(), L"FINDCRIME", MB_OK | MB_ICONINFORMATION);
    }
    void output(const Text &s, bool state = false)
    {
        auto path = dialog(true, state);
        if (!path.empty())
        {
            writeNew(path, utf8(s));
            info(L"Saved an unencrypted file. Use USB Vault to create a protected copy.");
        }
    }
    bool writing() const
    {
        return page == 6 || page == 8 || page == 10 || page == 11;
    }
    Text &draft()
    {
        return page == 6 ? c.notes : page == 10 ? profiles : scenario;
    }
    void sync()
    {
        if (writing() && page != 8)
        {
            int n = GetWindowTextLengthW(editor);
            Text s(n + 1, 0);
            GetWindowTextW(editor, s.data(), n + 1);
            s.resize(n);
            draft() = s;
        }
    }
    void layout()
    {
        RECT r{};
        GetClientRect(win, &r);
        MoveWindow(editor, 228 * r.right / W, 201 * r.bottom / H, 898 * r.right / W, 435 * r.bottom / H,
                   TRUE);
    }
    void navigate(int p)
    {
        sync();
        playing = false;
        feedback.clear();
        first = -1;
        page = p;
        if (p == 2 || p == 5)
        {
            position = 0;
            record = c.timeline().front();
        }
        if (writing())
        {
            Text s = p == 8 ? ReportGenerator::build(c) : draft();
            if (p == 8)
            {
                Text normalized;
                wchar_t prev = 0;
                for (auto a : s)
                {
                    if (a == L'\n' && prev != L'\r')
                        normalized += L'\r';
                    normalized += a;
                    prev = a;
                }
                s = normalized;
            }
            SendMessageW(editor, EM_SETREADONLY, p == 8, 0);
            SetWindowTextW(editor, s.c_str());
            layout();
            ShowWindow(editor, SW_SHOW);
        }
        else
            ShowWindow(editor, SW_HIDE);
    }
    void advance(int delta)
    {
        auto events = c.timeline();
        position = std::clamp(position + delta, 0, int(events.size()) - 1);
        record = events[position];
        if (position == int(events.size()) - 1)
            playing = false;
    }
    void tools(int id)
    {
        sync();
        if(id==815){showCampaign(win);return;}
        if (id == 800)
        {
            showVault(win);
            return;
        }
        if (id == 801)
        {
            output(c.save(), true);
            return;
        }
        if (id == 802)
        {
            auto path = dialog(false, true);
            if (path.empty())
                return;
            if (MessageBoxW(win, L"Replace the current investigation with this save?", L"Load case",
                            MB_YESNO) != IDYES)
                return;
            navigate(0);
            c.load(decode(readBytes(path, 100000)));
            group = 0;
            record = 1;
            person = 0;
            return;
        }
        if (id == 810)
        {
            info(ResearchJournal::sharedOrganizations(profiles));
            return;
        }
        if (id == 809)
        {
            output(page == 8 ? ReportGenerator::build(c) : draft());
            return;
        }
        if (id == 803 || id == 804)
        {
            if (id == 804 && index < 0)
            {
                info(L"Inspect an original file first.");
                return;
            }
            auto path = dialog(false);
            if (path.empty())
                return;
            Artifact f(path);
            if (id == 803)
            {
                bool duplicate = std::any_of(files.begin(), files.end(),
                                             [&](const Artifact &a) { return a.hash == f.hash; });
                feedback = duplicate ? L"Duplicate content detected in this session."
                                     : L"File inspected. Select Compare to check another copy.";
                files.push_back(f);
                index = int(files.size()) - 1;
                audit.push_back(f.stamp + L"  Imported " + f.name);
            }
            else
            {
                feedback =
                    (files[index].hash == f.hash ? L"IDENTICAL   /   " : L"DIFFERENT   /   ") + f.name;
                audit.push_back(f.stamp + L"  Compared " + files[index].name + L"   " + feedback);
            }
        }
        if (id == 805 || id == 806)
        {
            Text log = L"FINDCRIME   /   SESSION ACTIVITY\n";
            for (auto &s : audit)
                log += s + L"\n";
            if (id == 805)
                info(log);
            else
            {
                for (auto &f : files)
                    log += L"\n" + f.name + L"\n" + f.type + L" / " + f.match + L"\n" + f.hash + L"\n";
                output(log);
            }
        }
        if ((id == 807 || id == 808) && !files.empty())
        {
            index = std::clamp(index + (id == 807 ? -1 : 1), 0, int(files.size()) - 1);
            feedback.clear();
        }
    }
    void click(int id)
    {
        if (id < 0)
            return;
        if (id >= 800)
        {
            tools(id);
            return;
        }
        if (id < 100)
        {
            navigate(id - 10);
            return;
        }
        if (id < 200)
        {
            navigate(1);
            group = id - 100;
            record = records[group].front();
            return;
        }
        if (id < 300)
        {
            if (page == 0)
            {
                navigate(1);
                group = 0;
                for (int g = 0; g < 5; g++)
                    if (std::find(records[g].begin(), records[g].end(), id - 200) != records[g].end())
                        group = g;
            }
            record = id - 200;
            playing = false;
            if (page == 5)
            {
                auto v = c.timeline();
                position = int(std::find(v.begin(), v.end(), record) - v.begin());
            }
            return;
        }
        if (id == 301)
            c.collect(record);
        if (id == 310 || id == 312)
        {
            playing = false;
            advance(id == 310 ? -1 : 1);
        }
        if (id == 311)
        {
            if (position + 1 >= c.evidence().size())
                advance(-12);
            playing = !playing;
        }
        if (id >= 400 && id < 405)
            person = id - 400;
        if (id == 405)
            c.interview(person);
        if (id >= 500 && id < 506)
        {
            int a = id - 500;
            if (first < 0)
                first = a;
            else
            {
                if (first != a)
                    c.links.flip(c.linkIndex(first, a));
                first = -1;
            }
        }
        if (id >= 600 && id < 605)
            c.choose(id - 600);
        if (id == 605)
        {
            if (c.complete())
                navigate(8);
            else
                feedback = c.submit();
        }
        if (id >= 700 && id < 712)
            c.cite(id - 700);
    }
    int target(LPARAM l)
    {
        RECT r{};
        GetClientRect(win, &r);
        if (!r.right || !r.bottom)
            return -1;
        POINT p{short(LOWORD(l)) * W / r.right, short(HIWORD(l)) * H / r.bottom};
        for (auto &t : targets)
            if (PtInRect(&t.bounds, p))
                return t.id;
        return -1;
    }
    void paint()
    {
        PAINTSTRUCT ps;
        auto screen = BeginPaint(win, &ps);
        RECT r;
        GetClientRect(win, &r);
        dc = CreateCompatibleDC(screen);
        auto bitmap = CreateCompatibleBitmap(screen, W, H);
        auto old = SelectObject(dc, bitmap);
        SetBkMode(dc, TRANSPARENT);
        targets.clear();
        draw();
        SetStretchBltMode(screen, HALFTONE);
        SetBrushOrgEx(screen, 0, 0, nullptr);
        StretchBlt(screen, 0, 0, r.right, r.bottom, dc, 0, 0, W, H, SRCCOPY);
        SelectObject(dc, old);
        DeleteObject(bitmap);
        DeleteDC(dc);
        EndPaint(win, &ps);
    }
    LRESULT handle(UINT m, WPARAM w, LPARAM l)
    {
        switch (m)
        {
        case WM_CREATE:
            editor = CreateWindowW(L"EDIT", L"",
                                   WS_CHILD | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL,
                                   0, 0, 0, 0, win, nullptr, nullptr, nullptr);
            editFont = CreateFontW(-17, 0, 0, 0, 400, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY,
                                   0, L"Consolas");
            SendMessageW(editor, WM_SETFONT, (WPARAM)editFont, TRUE);
            SendMessageW(editor, EM_SETLIMITTEXT, 12000, 0);
            SetTimer(win, 10, 1600, nullptr);
            return 0;
        case WM_GETMINMAXINFO:
            ((MINMAXINFO *)l)->ptMinTrackSize = {890, 565};
            return 0;
        case WM_SIZE:
            if (editor)
                layout();
            InvalidateRect(win, nullptr, FALSE);
            return 0;
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORSTATIC:
            SetBkColor((HDC)w, slate);
            SetTextColor((HDC)w, ink);
            SetDCBrushColor((HDC)w, slate);
            return (LRESULT)GetStockObject(DC_BRUSH);
        case WM_PAINT:
            paint();
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_TIMER:
            if (playing)
            {
                advance(1);
                InvalidateRect(win, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEMOVE: {
            int n = target(l);
            if (n >= 0)
                SetCursor(LoadCursor(nullptr, IDC_HAND));
            if (n != hover)
            {
                hover = n;
                InvalidateRect(win, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            try
            {
                click(target(l));
            }
            catch (const std::exception &e)
            {
                MessageBoxA(win, e.what(), "FINDCRIME", MB_ICONWARNING);
            }
            InvalidateRect(win, nullptr, FALSE);
            UpdateWindow(win);
            return 0;
        case WM_CLOSE:
            if (MessageBoxW(win,
                            L"Exit FINDCRIME? Unsaved case progress and session tools will be cleared.",
                            L"Exit", MB_YESNO | MB_DEFBUTTON2) == IDYES)
                DestroyWindow(win);
            return 0;
        case WM_DESTROY:
            DeleteObject(editFont);
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(win, m, w, l);
    }
    static LRESULT CALLBACK route(HWND h, UINT m, WPARAM w, LPARAM l)
    {
        if (m == WM_NCCREATE)
        {
            auto self = (Workstation *)((CREATESTRUCTW *)l)->lpCreateParams;
            self->win = h;
            SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)self);
        }
        auto self = (Workstation *)GetWindowLongPtrW(h, GWLP_USERDATA);
        return self ? self->handle(m, w, l) : DefWindowProcW(h, m, w, l);
    }

  public:
    int run(HINSTANCE app)
    {
        WNDCLASSW wc{};
        wc.lpfnWndProc = route;
        wc.hInstance = app;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.lpszClassName = L"FindCrimeDesktop";
        RegisterClassW(&wc);
        RECT work{};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
        int width = std::min(1180, int(work.right - work.left)),
            height = std::min(740, int(work.bottom - work.top));
        if (!CreateWindowW(wc.lpszClassName, L"FINDCRIME     /     Digital Forensics Workstation",
                           WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                           work.left + (work.right - work.left - width) / 2,
                           work.top + (work.bottom - work.top - height) / 2, width, height, nullptr,
                           nullptr, app, this))
            return 1;
        showCampaign(win);
        UpdateWindow(win);
        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0)
        {
            HWND root = GetAncestor(msg.hwnd, GA_ROOT);
            if (root && root != win && !isCampaign(root) && msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE)
            {
                SendMessageW(root, WM_CLOSE, 0, 0);
                continue;
            }
            if (root && root != win && !isCampaign(root) && IsDialogMessageW(root, &msg))
                continue;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        return 0;
    }
};
} // namespace
int WINAPI WinMain(HINSTANCE app, HINSTANCE, LPSTR, int)
{
    SetErrorMode(SEM_FAILCRITICALERRORS);
    Workstation desktop;
    return desktop.run(app);
}
