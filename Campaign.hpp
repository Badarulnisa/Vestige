#pragma once
#include "Story.hpp"
#include "Interviews.hpp"
#include <algorithm>
#include <bitset>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>
namespace ledger
{
namespace fs = std::filesystem;
struct Progress
{
    unsigned seen = 0, talk = 0, pressed = 0, hints = 0, errors = 0;
    bool solved = false, filed = false;
    int job = 0;
    bool has(int n) const
    {
        return n >= 1 && n <= 6 && (seen & (1u << (n - 1)));
    }
};
class Campaign
{
    std::array<Progress, 20> history{};
    int part = 0, choices = 0, mode = 1, minutes = 0;
    string notes;
    static bool valid(const Progress &p, const Chapter &c)
    {
        if (p.seen > 63 || p.talk > 3 || p.pressed > 3 || (p.pressed & ~p.talk) || p.hints > 3 ||
            p.errors > 999 || p.job < -1 || p.job > 1000005)
            return false;
        for (int i = 0; i < 2; i++)
            if ((p.pressed & (1 << i)) && !p.has(c.people[i].proof))
                return false;
        return !p.filed || (p.solved && p.pressed && p.has(c.a) && p.has(c.b));
    }
    string spend(int cost, string result)
    {
        minutes = std::min(1000000, minutes + cost);
        auto &p = history[part];
        if (p.job > 0 && minutes >= p.job)
        {
            p.job = -1;
            result += "\n\nPHONE / Ayesha: " + current().partner;
        }
        return result;
    }
    static string upper(string s)
    {
        for (auto &c : s)
            c = char(std::toupper((unsigned char)c));
        return s;
    }

  public:
    explicit Campaign(int difficulty = 1) : mode(difficulty)
    {
    }
    bool done() const
    {
        return part == 20;
    }
    int chapter() const
    {
        return part;
    }
    Chapter current() const
    {
        auto c = scene(std::min(part, 19), choices);
        if (part == 4)
            c.opening = handoff() + "\n\n" + c.opening;
        return c;
    }
    const Progress &progress() const
    {
        return history[std::min(part, 19)];
    }
    const Briefing &guide() const
    {
        return briefings[std::min(part, 19)];
    }
    int difficulty() const
    {
        return mode;
    }
    int waiting() const
    {
        return std::max(0, progress().job - minutes);
    }
    bool canTest() const
    {
        for (const char *n = guide().sources; *n; ++n)
            if (!progress().has(*n - '0'))
                return false;
        return true;
    }
    bool interviewed() const
    {
        return part == 1 ? (progress().pressed & 1) != 0 : progress().pressed != 0;
    }
    string lastDecision() const
    {
        if (!part)
            return {};
        auto prior = scene(part - 1, choices);
        return (choices & (1 << (part - 1))) ? prior.left : prior.right;
    }
    string lead() const
    {
        auto &p = progress();
        if (done())
            return "Review the trail or export your final report.";
        if (p.filed)
            return "Your finding stands. Choose what happens next.";
        if (!p.seen)
            return part == 0 ? "Start with PC-04. Did anyone sign in after Ali left?"
                             : "Inspect a record at the scene. Read the source before deciding.";
        if (!interviewed())
        {
            if (part == 1)
                return "Ask Sara about her return. Find a record that places her at the desk.";
            if (!p.talk)
                return "Interview a witness. Show a record that tests their account.";
            return "Compare a witness's claim with a record. Look for a change in testimony.";
        }
        if (!p.solved)
            return canTest() ? "Open the analysis bench. Use the records to answer its question."
                             : "Visit the analysis bench to collect the source records.";
        if (!p.has(current().a) || !p.has(current().b))
            return "A piece of evidence is still missing. Inspect more records at the scene.";
        return "Build a finding. Choose a theory and link two records that prove it.";
    }
    string handoff() const
    {
        if (!(choices & 8))
            return "Open channel / A copy of the lead has already been forwarded to an unknown "
                   "extension.";
        if (!(choices & 2))
            return "Cold line / Sara has disconnected her phone. The duty roster is your last lead.";
        if ((choices & 7) == 7 && history[0].has(6) && history[3].has(6))
            return "Hidden connection / Sara recognizes the label 47 on the recorder tray. Meridian "
                   "House holds the original.";
        return "Protected witness / Sara agrees to meet Zain at first light.";
    }
    string ending() const
    {
        if (!done())
            return "Investigation in progress";
        auto first = [this](int chapter) { return (choices & (1 << (chapter - 1))) != 0; };
        if (!first(20))
            return resolution(0);
        if (!first(19))
            return resolution(1);
        if (!first(7) && !first(14))
            return resolution(2);
        if (!first(2) && !first(16))
            return resolution(3);
        if (first(2) && first(7) && first(12) && first(16) && history[0].has(6) && history[3].has(6) &&
            history[11].has(6) && history[19].has(6))
            return resolution(4);
        return resolution(5);
    }
    string status() const
    {
        std::ostringstream o;
        int clock = 197 + minutes;
        unsigned xp = 0;
        for (auto &p : history)
            if (p.filed)
                xp += 100 + (p.seen == 63 ? 20 : 0) + (p.hints == 0 ? 10 : 0) + (p.errors == 0 ? 10 : 0);
        static const char *acts[] = {"I  The Midnight Breach", "II  The Puppeteer",
                                     "III  The Missing Names", "IV  The Investigator",
                                     "V  The Black Ledger"};
        o << "ACT " << acts[std::min(part, 19) / 4] << "   "
          << (done() ? "EPILOGUE" : "CH " + to_string(part + 1) + "/20") << "    " << std::setfill('0')
          << std::setw(2) << (clock / 60) % 24 << ":" << std::setw(2) << clock % 60 << "    " << xp
          << " XP   "
          << (xp >= 2000  ? "Lead detective"
              : xp >= 700 ? "Investigator"
                          : "Trainee");
        if (done())
            return o.str() + "\n" + ending();
        auto &p = history[part];
        auto c = current();
        o << "\n"
          << c.title << "  |  Records " << std::bitset<6>(p.seen).count() << "/6   Follow-up "
          << (p.pressed ? "done" : "pending") << "   Puzzle " << (p.solved ? "done" : "pending")
          << "   Hints " << (mode == 0 ? "unlimited" : to_string(3 - mode - int(p.hints)));
        if (p.job > 0)
            o << "   Call in " << p.job - minutes << "m";
        o << "\n"
          << (p.filed     ? "Decide how to proceed. Enter D for the choices."
              : mode == 2 ? "Build a supported finding. Enter F for theories."
                          : c.objective);
        return o.str();
    }
    string controls() const
    {
        if (done())
            return "R report   E export   S 1-3 save   0 return";
        auto c = current();
        auto &p = history[part];
        string s;
        for (int i = 0; i < 6; i++)
            s += to_string(i + 1) + (p.has(i + 1) ? " + " : "   ") + c.records[i].title +
                 (i % 2 ? "\n" : string(33 - c.records[i].title.size(), ' '));
        return s + "7 " + c.people[0].name + "   8 " + c.people[1].name +
               "   Talk first, then type witness and exhibit, e.g. 7 2\nP puzzle   F finding   D "
               "decision   H hint   A assign Ayesha   B briefing\nM memory   N notes   R report   E "
               "export   S 1-3 save   ? help   0 return";
    }
    string report() const
    {
        std::ostringstream out;
        out << "FINDCRIME / THE BLACK LEDGER / FICTIONAL TRAINING REPORT\n" << status() << "\n";
        for (int j = 0; j <= std::min(part, 19); j++)
        {
            auto c = scene(j, choices);
            auto &p = history[j];
            out << "\nCHAPTER " << j + 1 << " / " << c.title << "\n";
            for (int i = 1; i <= 6; i++)
                if (p.has(i))
                    out << "[" << i << "] " << c.records[i - 1].title << " / " << c.records[i - 1].body
                        << "\n";
            for (int i = 0; i < 2; i++)
            {
                auto &w = c.people[i];
                if (p.talk & (1 << i))
                    out << w.name << ": " << w.first << "\n";
                if (p.pressed & (1 << i))
                    out << "Response: " << w.reply << "\n";
            }
            if (p.job == -1)
                out << "Ayesha: " << c.partner << "\n";
            if (p.solved)
                out << "Analysis: " << c.why << "\n";
            if (p.filed)
                out << "Finding: " << c.options[c.finding - 1] << " [" << c.a << ", " << c.b << "]\n"
                    << c.conclusion << "\n";
            if (j < part)
                out << "Decision: " << ((choices & (1 << j)) ? c.left : c.right) << "\n";
        }
        out << "\nPersonal notes\n" << notes;
        return out.str();
    }
    string turn(const string &line)
    {
        std::istringstream in(line);
        string cmd, extra;
        in >> cmd;
        cmd = upper(cmd);
        if (cmd == "R")
            return report();
        if (cmd == "?")
            return "Inspect by number. Interview 7 or 8, then cite a record with two numbers.\nP shows "
                   "a puzzle. P followed by your answer submits it. F lists theories.\nF followed by "
                   "theory and two exhibit IDs files a finding. D 1 or D 2 advances.\nN followed by "
                   "text appends a note. A assigns research. B repeats the scene.\nActions cost story "
                   "minutes. No real-time deadline. Choices carry forward.";
        if (done())
            return "END OF THE BLACK LEDGER / Use R to review or E to export the investigation.";
        auto c = current();
        auto &p = history[part];
        if (cmd == "B")
            return string(guide().place) + "\n" + c.opening + "\n\nQUESTION / " + guide().goal + "\n" +
                   lead();
        if (cmd == "M")
        {
            if (part == 0)
                return "No prior chapters. Use R to review this chapter.";
            string memories = "Zain's earlier decisions";
            for (int i = 0; i < part; i++)
            {
                auto earlier = scene(i, choices);
                memories +=
                    "\n" + earlier.title + " / " + ((choices & (1 << i)) ? earlier.left : earlier.right);
            }
            return memories;
        }
        if (cmd == "N")
        {
            string s;
            std::getline(in >> std::ws, s);
            if (s.empty())
                return notes.empty() ? "N followed by text adds a note." : notes;
            if (notes.size() + s.size() > 11980)
                return "Notebook full.";
            notes += "Ch " + to_string(part + 1) + " / " + s + "\n";
            return "Note recorded.";
        }
        if (cmd.size() == 1 && cmd[0] >= '1' && cmd[0] <= '6')
        {
            int i = cmd[0] - '1';
            bool fresh = !p.has(i + 1);
            p.seen |= 1u << i;
            return spend(fresh ? 2 : 0, string(fresh ? "NEW RECORD / " : "REVIEW / ") +
                                            c.records[i].title + "\n" + c.records[i].body);
        }
        if (cmd == "7" || cmd == "8")
        {
            int i = cmd[0] - '7', flag = 1 << i;
            auto &w = c.people[i];
            auto &interview = guide().witnesses[i];
            string exchange = string("Zain / ") + interview.question + "\n" + w.name + " / " + w.first;
            if (!(p.talk & flag))
            {
                p.talk |= flag;
                return spend(5, exchange + "\nShow an inspected record with " + cmd +
                                    " followed by its number.");
            }
            if (!(in >> extra))
                return exchange + ((p.pressed & flag) ? "\nFOLLOW-UP / " + w.reply
                                                      : "\nShow an inspected record with " + cmd +
                                                            " followed by its number.");
            if (extra.size() != 1 || !p.has(extra[0] - '0'))
                return "Inspect that record first.";
            if (extra != to_string(w.proof))
            {
                auto response = interview.reaction[extra[0] - '1'];
                return spend(
                    1, w.name + " / " + string(response ? response : "Let's review my statement.") +
                           ((p.pressed & flag) ? "\n\nEarlier correction on file / " + w.reply : ""));
            }
            bool fresh = !(p.pressed & flag);
            p.pressed |= flag;
            string memory;
            if (part == 8 && i == 1 && history[3].has(5))
                memory = "\nZain opens the old clerk record. Kamran asks him to close it before anyone "
                         "sees the amendment.";
            if (part == 15 && i == 0 && history[11].has(6))
                memory = "\nAyesha recognizes the chalkboard. 'Two hands. Ask them separately when the "
                         "time comes.'";
            if (part == 19 && i == 0 && history[11].has(6))
                memory = "\nSara taps the photograph. 'Did you read the back of our roll too?'";
            if (part == 3 && i == 1 && history[0].has(6))
                memory = "\nZain shows Ayesha the old desk photograph. '47 / DO NOT RETIRE. Someone "
                         "knew the number was still in use.'";
            if (part == 2 && i == 1 && (history[0].pressed & 2))
                memory = "\nBilal remembers the early printout. 'You caught the time difference once "
                         "already. Ask who gets advance copies.'";
            return spend(fresh ? 3 : 0, "FOLLOW-UP / " + w.name + "\n" + w.reply + memory);
        }
        if (cmd == "A")
        {
            if (p.job == -1)
                return c.partner;
            if (p.job > 0)
                return spend(1, "Ayesha is checking the records. Keep investigating.");
            p.job = minutes + 4;
            return "Ayesha will call in four story minutes. Inspect new records or use A to wait one "
                   "minute.";
        }
        if (cmd == "H")
        {
            if (p.filed)
                return "Ayesha: The finding stands. Review the two decisions before moving on.";
            if (mode && p.hints >= unsigned(3 - mode))
                return "Hint allowance used. Revisit the records in the case report.";
            string hint;
            if (!p.hints)
                hint = c.hints[0];
            else if (p.hints == 1)
                hint = guide().method;
            else if (!interviewed())
                hint = "Show " + c.people[0].name + " the record titled " +
                       c.records[c.people[0].proof - 1].title + ".";
            else if (!p.solved)
                hint = "The result is " + c.answer + ". " + c.why;
            else
                hint = "Compare " + c.records[c.a - 1].title + " with " + c.records[c.b - 1].title +
                       ". Which claim do both support?";
            if (p.hints < 3)
                p.hints++;
            return "Ayesha: " + hint;
        }
        if (cmd == "P")
        {
            if (p.solved)
                return c.why;
            if (!(in >> extra))
                return c.question + "\nType P followed by the answer.";
            string trailing;
            if (upper(extra) != c.answer || (in >> trailing))
            {
                if (p.errors < 999)
                    p.errors++;
                return spend(2, string("Recheck the source records. ") + guide().method);
            }
            p.solved = true;
            return spend(2, "ANALYSIS VERIFIED / " + c.why);
        }
        if (cmd == "F")
        {
            if (p.filed)
                return c.conclusion + "\n" + c.decision + "\nD 1  " + c.left + "\nD 2  " + c.right;
            int theory, a, b;
            if (!(in >> theory >> a >> b))
                return "1  " + c.options[0] + "\n2  " + c.options[1] + "\n3  " + c.options[2] +
                       "\nEnter F <theory> <record> <record>. Complete P and one witness challenge "
                       "first.";
            if (part == 1 && !(p.pressed & 1))
                return "Challenge Sara with the frame first.";
            if (!p.solved || !p.pressed)
                return "Complete the puzzle and successfully challenge at least one witness.";
            if (!p.has(a) || !p.has(b) || a == b)
                return "Cite two different inspected records.";
            if (theory != c.finding || !((a == c.a && b == c.b) || (a == c.b && b == c.a)))
            {
                if (p.errors < 999)
                    p.errors++;
                string feedback;
                if (theory != c.finding)
                {
                    if (part == 0)
                        feedback = theory == 1 ? "An account name cannot tell you who was at the "
                                                 "keyboard. Was a password entered?"
                                               : "What destination does the copy receipt name?";
                    else if (part == 1)
                        feedback =
                            "A camera can place someone at a computer. Can it prove who made the plan?";
                    else
                        feedback =
                            string(guide().goal) +
                            " Check whether the records actually support every word of that theory. " +
                            c.hints[0];
                }
                else
                {
                    int missing = (a == c.a || b == c.a) ? c.b : c.a;
                    feedback = "Your claim needs a stronger link. Compare your pair with " +
                               c.records[missing - 1].title + ".";
                }
                return spend(3, "Review required. " + feedback);
            }
            p.filed = true;
            return spend(1, "FINDING ACCEPTED\n" + c.conclusion + "\n" + c.decision + "\nD 1  " +
                                c.left + "\nD 2  " + c.right);
        }
        if (cmd == "D")
        {
            if (!p.filed)
                return "File a supported finding first. Enter F.";
            if (!(in >> extra) || (extra != "1" && extra != "2"))
                return c.decision + "\nD 1  " + c.left + "\nD 2  " + c.right;
            if (extra == "1")
                choices |= 1 << part;
            part++;
            minutes = std::min(1000000, minutes + 5);
            return "DECISION RECORDED / " + (extra == "1" ? c.left : c.right) + "\n\n" +
                   (done() ? turn("END") : turn("B"));
        }
        return "Enter ? for commands.";
    }
    string save() const
    {
        std::ostringstream o;
        o << "LEDGER2 " << part << " " << choices << " " << mode << " " << minutes << "\n";
        for (auto &p : history)
            o << p.seen << " " << p.talk << " " << p.pressed << " " << p.hints << " " << p.errors << " "
              << p.solved << " " << p.filed << " " << p.job << "\n";
        return o.str() + notes;
    }
    static Campaign load(const string &s)
    {
        Campaign g;
        std::istringstream in(s);
        string magic;
        auto fail = []() { throw std::runtime_error("Invalid campaign save."); };
        if (!(in >> magic >> g.part >> g.choices >> g.mode >> g.minutes) ||
            (magic != "LEDGER1" && magic != "LEDGER2") || g.part < 0 ||
            g.part > (magic == "LEDGER1" ? 4 : 20) || g.mode < 0 || g.mode > 2 || g.choices < 0 ||
            g.choices >= (1 << g.part) || g.minutes < 0 || g.minutes > 1000000)
            fail();
        for (int i = 0; i < (magic == "LEDGER1" ? 4 : 20); i++)
        {
            auto &p = g.history[i];
            if (!(in >> p.seen >> p.talk >> p.pressed >> p.hints >> p.errors >> p.solved >> p.filed >>
                  p.job) ||
                (i > g.part && (p.seen || p.talk || p.pressed || p.solved || p.filed || p.job ||
                                p.hints || p.errors)) ||
                (i == 1 && p.filed && !(p.pressed & 1)) || !valid(p, scene(i, g.choices)) ||
                (i < g.part && !p.filed) || (g.mode && p.hints > unsigned(3 - g.mode)))
                fail();
        }
        if (in.get() != '\n')
            fail();
        g.notes = string(std::istreambuf_iterator<char>(in), {});
        if (g.notes.size() > 12000)
            fail();
        return g;
    }
};
} // namespace ledger
