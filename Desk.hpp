#pragma once
#include "Session.hpp"
namespace ledger
{
// Both front ends use the same choices. Campaign owns the facts and verdicts.
struct Action
{
    string key, label;
};
struct Page
{
    string tag, title, body, objective, tip;
    std::vector<Action> buttons;
    bool typing = false, scene = false;
    void add(string key, string label)
    {
        buttons.push_back({key, label});
    }
};
class Desk
{
    Session session;
    bool desktop;
    string view = "title", notice, callback;
    bool retainPair = false;
    int witness = 0, record = 0, theory = 0, first = 0, second = 0, pending = 0;
    const Campaign &game() const
    {
        return session.game();
    }
    void run(const string &cmd, bool show = false)
    {
        session.submit(cmd);
        auto &msg = session.response();
        auto pos = msg.find("PHONE /");
        if (pos != string::npos)
            callback = msg.substr(pos);
        if (show || msg.find("Storage error") == 0)
            notice = msg.substr(0, pos);
    }
    void open(int n)
    {
        run(to_string(n));
        if (!session.playing())
        {
            notice = session.response();
            view = "title";
            return;
        }
        view = "hub";
        theory = first = second = 0;
    }
    static string num(int i)
    {
        return to_string(i);
    }
    static string evidence(const Chapter &c, int n)
    {
        auto &r = c.records[n - 1];
        return "[" + num(n) + "] " + r.title + "\n" + r.body;
    }
    static void listed(Page &v, const Chapter &c, const Progress &p, const string &prefix, int skip = 0)
    {
        for (int n = 1; n <= 6; n++)
            if (p.has(n) && n != skip)
                v.add(prefix + num(n), c.records[n - 1].title);
    }
    static bool oneOf(const string &v, std::initializer_list<const char *> choices)
    {
        for (auto s : choices)
            if (v == s)
                return true;
        return false;
    }

  public:
    enum Exit
    {
        stay,
        quit,
        classic,
        vault
    };
    explicit Desk(fs::path path, bool win = false) : session(std::move(path)), desktop(win)
    {
    }
    const Campaign &state() const
    {
        return game();
    }
    bool active() const
    {
        return session.playing();
    }
    bool entering() const
    {
        return view == "note" || (view == "lab" && game().canTest() && !game().progress().solved);
    }
    string back() const
    {
        if (view == "title")
            return "quit";
        if (!active())
            return "title";
        if (view == "hub")
            return "menu";
        if (view == "record")
            return "scene";
        if (view == "talk")
            return "people";
        if (view == "note")
            return "notes";
        if (view == "ask")
            return "talk";
        if (view == "pin2")
            return "pin1";
        if (view == "link")
            return "pin2";
        if (view == "pin1" && theory)
            return "theories";
        if (oneOf(view, {"write", "report", "notes", "memory", "export"}))
            return "files";
        return "hub";
    }
    Page page() const
    {
        Page v;
        v.typing = entering();
        if (!active())
        {
            v.tag = "LAHORE    /    03:17 AM    /    NEXORA TECHNOLOGIES";
            v.title = "The Black Ledger";
            v.body = "A file worth firing someone over. A printer that started seven minutes too early. "
                     "And a man outside in the rain who swears he signed out.\n\nYou are Zain Mirza, an "
                     "independent investigator. Someone copied a restricted archive from the finance "
                     "floor. HR is already printing Ali Khan's dismissal.\n\nWalk the scene, question "
                     "the people who were there and put your evidence on the record.";
            v.objective = "CASE 01     /     5 acts     /     20 chapters     /     6 endings";
            v.tip = "Start on Rookie for unlimited hints. Your progress saves as you investigate.";
            if (view == "title")
            {
                if (session.saved(0))
                    v.add("load0", "Resume investigation");
                v.add("new", "Start a new case");
                v.add("how", "How to investigate");
                for (int i = 1; i <= 3; i++)
                    if (session.saved(i))
                        v.add("load" + num(i), "Load manual save " + num(i));
                v.add("classic", desktop ? "Classic & forensic tools" : "Classic investigation");
                if (desktop)
                    v.add("vault", "Open USB Vault");
                v.add("quit", "Exit game");
            }
            else if (view == "new")
            {
                v.title = "Choose your difficulty";
                v.body = "Every difficulty tells the same story. The difference is how often you can "
                         "ask your partner for a hint.\n\nRookie     Unlimited hints\nDetective  Two "
                         "per chapter\nExpert     One per chapter\n\nReading a clue again is free. "
                         "Taking your time will never cost you the case.";
                v.add("start1", "Rookie");
                v.add("start2", "Detective");
                v.add("start3", "Expert");
                v.add("title", "Back");
            }
            else if (view == "replace")
            {
                v.title = "Replace your autosave?";
                v.body = "This will replace your current progress. Manual slots are safe. To keep this "
                         "investigation, go back and resume it, then save to a slot in Case files.";
                v.add("title", "Keep my autosave");
                v.add("replaceNow", "Replace and continue");
            }
            else
            {
                v.title = "Your first investigation";
                v.body =
                    "1   Pick an object at the scene. Read what it actually records.\n\n2   Ask a "
                    "witness a question. Show a record that tests their answer. Get at least one "
                    "correction.\n\n3   At the bench, compare the sources and type your result.\n\n4   "
                    "Choose a theory. Pin two different records to it. File only when both support your "
                    "claim.\n\n5   Choose how to follow up. Your decisions change later scenes.";
                v.add("new", "Choose difficulty");
                v.add("title", "Back");
            }
        }
        else
        {
            auto &g = game();
            auto &p = g.progress();
            auto &b = g.guide();
            auto c = g.current();
            auto &w = c.people[witness];
            auto &q = b.witnesses[witness];
            v.tag = b.place;
            v.objective = g.done() ? "Case closed   /   The Black Ledger" : b.goal;
            v.tip = g.lead();
            if (view == "hub" && g.done())
            {
                v.title = "The Black Ledger";
                v.body = g.ending();
                v.tag = "EPILOGUE    /    20 FINDINGS";
                v.add("report", "Read the final report");
                v.add("export", "Export report");
                v.add("files", "Case files");
                v.add("menu", "Main menu");
            }
            else if (view == "hub")
            {
                v.title = c.title;
                v.body = c.opening;
                if (g.chapter())
                    v.body += "\n\nYour last decision / " + g.lastDecision();
                if (p.filed)
                {
                    v.body = c.conclusion + "\n\n" + c.decision;
                    v.add("decide", "Make the decision");
                }
                else if (p.seen)
                {

                    v.body = "ON FILE\n" + num(int(std::bitset<6>(p.seen).count())) +
                             " of 6 records   /   " +
                             (g.interviewed() ? "Statement revised" : "Interview open") + "\n";
                    for (int n = 0; n < 2; n++)
                        if (p.pressed & (1 << n))
                            v.body += "\n" + c.people[n].name + " / " + c.people[n].reply + "\n";
                    v.body += p.solved ? "\nANALYSIS / " + c.why : "\nBENCH / " + c.question;
                    if (!p.pressed)
                        v.body += "\n\n" + c.opening;
                }
                v.add("scene", "Inspect the scene");
                v.add("people", "Interview witnesses");
                v.add("lab", "Analysis bench");
                if (!p.filed)
                    v.add("theories", "Build a finding");
                v.add("pin1free", "Compare records");
                v.add("partner", p.job < 0 ? "Read Ayesha's reply"
                                 : p.job   ? "Check call (" + num(g.waiting()) + "m)"
                                           : "Call Ayesha");
                if (!p.filed)
                    v.add("hint", g.difficulty()
                                      ? "Hint (" + num(3 - g.difficulty() - int(p.hints)) + " left)"
                                      : "Ask for a hint");
                v.add("files", "Case files & saves");
                v.add("menu", "Main menu");
            }
            else if (view == "scene")
            {
                v.title = "Inspect the scene";
                v.scene = true;
                v.tip = "Select a source. Green marks a collected record. You can revisit any source.";
                v.body = "Select a source to examine it. A + means the record is in your case file.\n";
                for (int n = 1; n <= 6; n++)
                {
                    v.add("read" + num(n), string(p.has(n) ? "+ " : "  ") + c.records[n - 1].title);
                    if (p.has(n))
                        v.body += "\n" + evidence(c, n) + "\n";
                }
                if (!p.seen)
                    v.body += "\n" + c.opening;
                v.add("people", "Interview witnesses");
                v.add("hub", "Case desk");
            }
            else if (view == "record")
            {
                v.tag = "EVIDENCE   /   " + num(record) + " OF 6   /   " + b.place;
                v.title = c.records[record - 1].title;
                v.body = c.records[record - 1].body;
                if (!g.chapter())
                {
                    static const char *observations[] = {
                        "A session is what stays open while someone works. Ask Ali whether he closed "
                        "his before leaving.",
                        "The camera covers one exit. What could you check to find out whether Ali "
                        "signed out?",
                        "The drive was connected. Find a receipt with the same drive ID to see what "
                        "went onto it.",
                        "VX-8821 is the destination. Find out when it was connected and how the desktop "
                        "was unlocked.",
                        "The letter came first. Ask Bilal when he alerted management.",
                        "47 could be a desk, a file or a person. Keep this photograph for later."};
                    v.body += "\n\nZAIN'S NOTE\n" + string(observations[record - 1]);
                }
                v.add("scene", "Inspect another source");
                for (int n = 0; n < 2; n++)
                    v.add("meet" + num(n), "Question " + c.people[n].name);
                if (std::bitset<6>(p.seen).count() >= 2)
                    v.add("pair", "Compare with another");
                v.add("lab", "Analysis bench");
                v.add("hub", "Case desk");
            }
            else if (view == "people")
            {
                v.title = "Interview room";
                v.body = "Ask for their account, then show one of your records. Look for a claim you "
                         "can test.\n";
                for (int n = 0; n < 2; n++)
                {
                    auto &person = c.people[n];
                    auto &interview = b.witnesses[n];
                    v.add("meet" + num(n), person.name + " / " + interview.role);
                    v.body += "\n" + person.name + "   /   " + interview.role + "\n" +
                              ((p.pressed & (1 << n)) ? person.reply
                               : (p.talk & (1 << n))  ? person.first
                                                      : interview.question) +
                              "\n";
                }
                v.add("scene", "Inspect the scene");
                v.add("hub", "Case desk");
            }
            else if (view == "talk" || view == "ask")
            {
                v.tag = "INTERVIEW    /    " + string(q.role);
                v.title = w.name;
                if (view == "talk")
                {
                    v.body = string("ZAIN\n") + q.question + "\n\n" + w.name + "\n" + w.first;
                    if (p.pressed & (1 << witness))
                        v.body += "\n\nREVISED STATEMENT\n" + w.reply;
                }
                else
                    v.body = "YOU SHOWED\n" + evidence(c, record);
                v.tip = p.seen
                            ? "Select a record to show " + w.name + ". You can return with new evidence."
                            : "Collect a record at the scene, then return to test this account.";
                listed(v, c, p, "show");
                v.add("scene", "Collect more evidence");
                v.add("people", "Other interviews");
                v.add("hub", "Case desk");
            }
            else if (view == "lab")
            {
                v.tag = "ANALYSIS BENCH   /   " + string(b.place);
                v.title = p.solved ? "Analysis verified" : "Check the evidence";
                v.body = c.question + "\n";
                for (auto n = b.sources; *n; n++)
                {
                    int id = *n - '0';
                    if (p.has(id))
                        v.body += "\n" + evidence(c, id) + "\n";
                    else
                        v.add("bench" + num(id), "Read " + c.records[id - 1].title);
                }
                if (p.solved)
                {
                    v.body += "\n" + c.why;
                    v.add("theories", "Build a finding");
                }
                else if (v.typing)
                {
                    v.tip = "Type a result and press Enter. Backspace edits your answer.";
                    v.add("check", "Check my answer");
                }
                else
                    v.tip = "Open the source records here. Then type your answer.";
                if (!p.solved)
                    v.add("hint", "Ask for a hint");
                v.add("hub", "Case desk");
            }
            else if (view == "theories")
            {
                v.title = "Build a finding";
                v.tag = "CASE BOARD    /    THEORY";
                if (!g.interviewed() || !p.solved || std::bitset<6>(p.seen).count() < 2)
                {
                    v.body = "Before you can file, your report needs the following.\n";
                    if (!g.interviewed())
                    {
                        v.body += g.chapter() == 1
                                      ? "\nA response from Sara about the desk frame."
                                      : "\nA witness who revises their statement after seeing a record.";
                        v.add("people", "Interview witnesses");
                    }
                    if (!p.solved)
                    {
                        v.body += "\nA verified analysis at the bench.";
                        v.add("lab", "Analysis bench");
                    }
                    if (std::bitset<6>(p.seen).count() < 2)
                    {
                        v.body += "\nAt least two inspected records.";
                        v.add("scene", "Inspect the scene");
                    }
                }
                else
                {
                    v.body = retainPair
                                 ? "Choose a theory to test with the two records you pinned.\n\n" +
                                       evidence(c, first) + "\n\n" + evidence(c, second)
                                 : "Which claim can you defend? Choose it, then pin two supporting "
                                   "records. Nothing is filed until you confirm.\n\n" +
                                       c.why;
                    for (int n = 0; n < 2; n++)
                        if (p.pressed & (1 << n))
                            v.body += "\n\n" + c.people[n].name + " / " + c.people[n].reply;
                    for (int n = 1; n <= 3; n++)
                        v.add("idea" + num(n), c.options[n - 1]);
                }
                v.add("hub", "Case desk");
            }
            else if (oneOf(view, {"pin1", "pin2", "link"}))
            {
                v.tag = "CASE BOARD    /    " + string(theory ? "FINDING" : "FREE COMPARISON");
                v.title = view == "pin1"   ? "Pin your first record"
                          : view == "pin2" ? "Choose a second record"
                                           : "Test the link";
                v.body =
                    theory ? "THEORY\n" + c.options[theory - 1]
                           : "Which detail connects these sources? Look at the names, times and places.";
                if (view != "pin1")
                    v.body += "\n\n" + evidence(c, first);
                if (view == "link")
                {
                    v.body += "\n\n" + evidence(c, second);
                    if (theory)
                        v.add("file", "File this finding");
                    else if (!p.filed)
                        v.add("theories", "Build a finding");
                    v.add("pin2", "Change second record");
                    v.add("pin1", "Change first record");
                    if (theory)
                        v.add("theories", "Change theory");
                }
                else
                {
                    listed(v, c, p, view == "pin1" ? "one" : "two", view == "pin1" ? 0 : first);
                    if (v.buttons.empty())
                        v.body += "\n\nInspect two different records at the scene to make a comparison.";
                }
                v.add("scene", "Inspect the scene");
                v.add("hub", "Case desk");
            }
            else if (view == "decide")
            {
                v.title = "Finding accepted";
                v.tag = "CHAPTER CLOSED    /    NEXT MOVE";
                v.body = c.options[c.finding - 1] + "\n\n" + c.conclusion + "\n\n" + c.decision;
                v.tip =
                    "Choosing an action advances the story. Save a slot first to revisit this decision.";
                v.add("choose1", c.left);
                v.add("choose2", c.right);
                v.add("files", "Save before choosing");
                v.add("hub", "Case desk");
            }
            else if (view == "files")
            {
                v.title = "Case files";
                v.body = g.done() ? g.ending() : c.opening;
                v.tag = "ARCHIVE    /    " + string(b.place);
                if (!g.done())
                {
                    v.add("notes", "Notebook");
                    v.add("memory", "Past decisions");
                }
                v.add("report", "Read case report");
                v.add("export", "Export report");
                if (desktop)
                    v.add("vault", "Open USB Vault");
                for (int n = 1; n <= 3; n++)
                    v.add("save" + num(n),
                          "Save slot " + num(n) + (session.saved(n) ? " / used" : " / free"));
                v.add("hub", "Case desk");
            }
            else if (view == "write")
            {
                v.title = "Overwrite slot " + num(pending) + "?";
                v.body = "The previous manual save in this slot will be lost.";
                v.add("files", "Keep old save");
                v.add("confirm", "Overwrite this slot");
            }
            else
            {
                v.title = view == "note"     ? "Write a note"
                          : view == "notes"  ? "Notebook"
                          : view == "memory" ? "Decision history"
                          : view == "export" ? "Report export"
                                             : "Investigation report";
                if (view == "note")
                {
                    v.body = "Record your own theory. Your note will be included in the report.";
                    v.add("append", "Save note");
                }
                if (view == "notes")
                    v.add("note", "Add a note");
                if (view == "report")
                    v.add("export", "Export report");
                if (desktop && view == "export")
                    v.add("vault", "Open USB Vault");
                v.add("files", "Case files");
                v.add("hub", "Case desk");
            }
        }
        if (!notice.empty())
            v.body = notice + (v.body.empty() ? "" : "\n\n" + v.body);
        if (!callback.empty())
            v.body = callback + "\n\n" + v.body;
        if (!notice.empty() || !callback.empty())
            v.scene = false;
        return v;
    }
    Exit act(string key, string input = "")
    {
        if (key == "vault")
            return vault;
        if (key == "quit")
            return quit;
        if (key == "classic")
            return classic;
        if (key == "back")
            return act(back());
        int n = key.back() - '0';
        string action = key.substr(0, key.size() - 1);
        if (key == "theories")
            retainPair = (view == "link" && theory == 0);
        if (key != "hint" && key != "partner")
            notice.clear();
        callback.clear();
        if (key == "menu")
        {
            run("0");
            view = "title";
        }
        else if (action == "load")
        {
            if (n && session.saved(0))
            {
                pending = n + 4;
                view = "replace";
            }
            else
                open(n + 4);
        }
        else if (action == "start")
        {
            if (session.saved(0))
            {
                pending = n;
                view = "replace";
            }
            else
                open(n);
        }
        else if (key == "replaceNow")
            open(pending);
        else if (action == "read" || action == "bench")
        {
            record = n;
            run(num(n));
            view = action == "read" ? "record" : "lab";
        }
        else if (action == "meet")
        {
            witness = n;
            run(num(n + 7));
            view = "talk";
        }
        else if (action == "show")
        {
            record = n;
            run(num(witness + 7) + " " + num(n), true);
            view = "ask";
        }
        else if (key == "hint" || key == "partner")
        {
            run(key == "hint" ? "H" : "A", true);
        }
        else if (key == "check")
        {
            if (input.empty())
                notice = "Enter your result first.";
            else
            {
                run("P " + input, true);
                if (game().progress().solved && notice.find("ANALYSIS VERIFIED") == 0)
                    notice.clear();
            }
        }
        else if (action == "idea")
        {
            theory = n;
            view = retainPair ? "link" : "pin1";
            retainPair = false;
        }
        else if (key == "pin1free")
        {
            theory = 0;
            view = "pin1";
        }
        else if (action == "one" || key == "pair")
        {
            if (key == "pair")
                theory = 0;
            first = key == "pair" ? record : n;
            view = "pin2";
        }
        else if (action == "two")
        {
            second = n;
            view = "link";
        }
        else if (key == "file")
        {
            run("F " + num(theory) + " " + num(first) + " " + num(second), true);
            if (game().progress().filed)
            {
                view = "decide";
                if (notice.find("FINDING ACCEPTED") == 0)
                    notice.clear();
            }
        }
        else if (action == "choose")
        {
            run("D " + num(n));
            theory = 0;
            view = "hub";
        }
        else if (action == "save" || key == "confirm")
        {
            if (key != "confirm" && session.saved(n))
            {
                pending = n;
                view = "write";
            }
            else
            {
                run("S " + num(key == "confirm" ? pending : n), true);
                view = "files";
            }
        }
        else if (key == "report" || key == "export" || key == "notes" || key == "memory")
        {
            view = key;
            run(key == "report" ? "R" : key == "export" ? "E" : key == "notes" ? "N" : "M", true);
            if (notice == "N followed by text adds a note.")
                notice = "Your notebook is empty.";
        }
        else if (key == "append")
        {
            if (input.empty())
                notice = "Write a note first.";
            else
            {
                run("N " + input, true);
                if (notice == "Note recorded.")
                {
                    view = "notes";
                    run("N", true);
                }
            }
        }
        else
            view = key;
        return stay;
    }
};
} // namespace ledger
