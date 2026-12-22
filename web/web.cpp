// Browser front end: same Screen layout as the desktop, painted on a canvas.
#include "../Screen.hpp"
#include <emscripten.h>
static ledger::Screen *ui;
static std::string out;
static std::string quote(const std::string &s)
{
    std::string r = "\"";
    for (char c : s)
    {
        if (c == '"' || c == '\\') r += '\\';
        r += c;
    }
    return r + "\"";
}
extern "C"
{
EMSCRIPTEN_KEEPALIVE const char *frame(int w, int h)
{
    if (!ui) ui = new ledger::Screen(ledger::fs::path("/save"), false);
    ui->draw(w, h);
    out = "[";
    for (auto &p : ui->paint)
    {
        auto b = p.box;
        out += "[" + std::to_string(b.x) + "," + std::to_string(b.y) + "," + std::to_string(b.w) + "," +
               std::to_string(b.h) + "," + std::to_string(p.bg) + "," + std::to_string(p.fg) + "," +
               quote(p.text) + "," + (p.strong ? "1" : "0") + "],";
    }
    if (out.size() > 1) out.pop_back();
    out += "]";
    return out.c_str();
}
static int code(ledger::Desk::Exit e) { return int(e != ledger::Desk::stay && e != ledger::Desk::quit); }
EMSCRIPTEN_KEEPALIVE int click(int x, int y) { return code(ui->click(x, y)); }
EMSCRIPTEN_KEEPALIVE int go(int back) { return code(ui->go(back ? "back" : "")); }
EMSCRIPTEN_KEEPALIVE void arrow(int d) { ui->move(d); }
EMSCRIPTEN_KEEPALIVE void page(int d) { ui->shift(d * ui->step); }
EMSCRIPTEN_KEEPALIVE void key(int c) { ui->type(c); }
EMSCRIPTEN_KEEPALIVE int over(int x, int y) { return ui->hit(x, y) != -1; }
}
