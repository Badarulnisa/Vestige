#include "Screen.hpp"
#include <chrono>
#include <iostream>
#include <set>
using namespace ledger;
static void require(bool ok, string why)
{
    if (!ok)
        throw std::runtime_error(why);
}
static void pick(Screen &ui, const string &id)
{
    for (int i = 0; i < int(ui.page.buttons.size()); i++)
        if (ui.page.buttons[i].key == id)
        {
            ui.focus = i;
            for (auto size : {std::pair<int, int>{68, 20}, {80, 25}, {108, 32}})
            {
                ui.draw(size.first, size.second);
                bool found = false;
                for (auto &op : ui.paint)
                {
                    auto r = op.box;
                    require(r.x >= 0 && r.y >= 0 && r.x + r.w <= ui.width && r.y + r.h <= ui.height &&
                                int(op.text.size()) <= r.w,
                            "Paint overflow " + ui.page.title);
                }
                for (auto t : ui.targets)
                    if (t.index == i && ui.hit(t.box.x, t.box.y) == i)
                        found = true;
                require(found, "Missing click target " + id);
            }
            for (auto t : ui.targets)
                if (t.index == i)
                {
                    require(ui.click(t.box.x, t.box.y) == Desk::stay, "Unexpected exit");
                    return;
                }
        }
    throw std::runtime_error("No action " + id + " in " + ui.page.title);
}
int main()
{
    auto dir =
        fs::temp_directory_path() /
        ("findcrime-test-" + to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    Screen ui(dir);
    pick(ui, "new");
    pick(ui, "start1");
    pick(ui, "partner");
    pick(ui, "scene");
    pick(ui, "read2");
    pick(ui, "meet0");
    require(ui.page.body.find("PHONE /") != string::npos, "Lost incoming call");
    pick(ui, "show2");
    require(ui.page.body.find("blue folder") != string::npos, "Missing specific response");
    pick(ui, "hub");
    pick(ui, "files");
    pick(ui, "notes");
    pick(ui, "note");
    for (char ch : string("Keep the blue folder."))
        ui.type(ch);
    pick(ui, "append");
    pick(ui, "files");
    pick(ui, "save1");
    pick(ui, "save1");
    pick(ui, "files");
    pick(ui, "hub");
    pick(ui, "menu");
    pick(ui, "new");
    pick(ui, "start3");
    pick(ui, "title");
    pick(ui, "load0");
    require(ui.desk.state().progress().has(2), "Opening menu replaced autosave");
    for (int i = 0; i < 20; i++)
    {
        auto c = ui.desk.state().current();
        require(ui.desk.state().chapter() == i, "Chapter mismatch");
        pick(ui, "theories");
        pick(ui, "hub");
        pick(ui, "scene");
        for (int a = 1; a <= 6; a++)
        {
            pick(ui, "read" + to_string(a));
            pick(ui, "scene");
        }
        pick(ui, "people");
        for (int w = 0; w < 2; w++)
        {
            pick(ui, "meet" + to_string(w));
            std::set<string> reactions;
            for (int k = 1; k <= 6; k++)
            {
                auto line = briefings[i].witnesses[w].reaction[k - 1];
                require((line == nullptr) == (k == c.people[w].proof), "Interview key mismatch");
                if (!line)
                    continue;
                pick(ui, "show" + to_string(k));
                reactions.insert(line);
                require(ui.page.body.find(line) != string::npos, "No clue-specific response");
            }
            require(reactions.size() == 5, "Duplicate evidence reaction");
            pick(ui, "show" + to_string(c.people[w].proof));
            require(ui.page.body.find(c.people[w].reply) != string::npos, "Missing correction");
            pick(ui, "people");
            pick(ui, "meet" + to_string(w));
            require(ui.page.body.find(c.people[w].reply) != string::npos, "Forgot corrected statement");
            pick(ui, "people");
        }
        pick(ui, "hub");
        pick(ui, "lab");
        require(ui.page.typing, "Locked analysis");
        ui.type('x');
        pick(ui, "check");
        require(ui.page.body.find("Recheck") != string::npos, "Silent error");
        for (char ch : c.answer)
            ui.type(ch);
        pick(ui, "check");
        pick(ui, "theories");
        pick(ui, "idea" + to_string(c.finding % 3 + 1));
        pick(ui, "one1");
        pick(ui, "two2");
        pick(ui, "file");
        require(ui.page.body.find("Review required") != string::npos, "Missing feedback");
        pick(ui, "hub");
        pick(ui, "pin1free");
        pick(ui, "one" + to_string(c.b));
        pick(ui, "two" + to_string(c.a));
        pick(ui, "theories");
        pick(ui, "idea" + to_string(c.finding));
        pick(ui, "file");
        pick(ui, "choose1");
    }
    require(ui.desk.state().done(), "No epilogue");
    pick(ui, "report");
    require(ui.page.body.find("Keep the blue folder.") != string::npos, "Missing note");
    pick(ui, "export");
    require(fs::exists(dir / "Report-1.txt"), "Export missing");
    pick(ui, "hub");
    pick(ui, "menu");
    pick(ui, "load1");
    pick(ui, "replaceNow");
    require(ui.desk.state().chapter() == 0, "Wrong save restored");
    fs::remove_all(dir);
    std::cout << "20 chapters via buttons, 240 exhibit responses, three layout sizes, saves and export "
                 "passed.\n";
}
