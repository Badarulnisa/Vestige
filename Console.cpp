// The interactive campaign and Classic share this console entry point.
#include "Investigation.hpp"
#include "Terminal.hpp"
#include <codecvt>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <locale>

namespace
{
#ifdef _WIN32
using Converter = std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>>;
#else
using Converter = std::wstring_convert<std::codecvt_utf8<wchar_t>>;
#endif
std::string utf8(const Text &s)
{
    return Converter().to_bytes(s);
}
struct EndOfInput
{
};
class ConsoleGame
{
    Investigation game;
    bool dirty = false;
    std::string ask(const std::string &prompt)
    {
        std::cout << prompt << std::flush;
        std::string answer;
        if (!std::getline(std::cin, answer))
            throw EndOfInput{};
        if (!answer.empty() && answer.back() == '\r')
            answer.pop_back();
        return answer;
    }
    int number(const std::string &prompt, int maximum)
    {
        for (;;)
        {
            std::istringstream input(ask(prompt));
            int n;
            char extra;
            if (input >> n && !(input >> extra) && n >= 0 && n <= maximum)
                return n;
            std::cout << "Enter a number from 0 to " << maximum << ".\n";
        }
    }
    bool yes(const std::string &prompt)
    {
        auto a = ask(prompt + " [y/N] ");
        return a == "y" || a == "Y";
    }
    void row(int id)
    {
        const Evidence &e = game.item(id);
        std::cout << "  EV-" << utf8(two(id + 1)) << "   DEC " << utf8(e.time()) << "   "
                  << utf8(e.title())
                  << (game.cited(id)            ? "  [cited]"
                      : game.evidence().has(id) ? "  [+]"
                                                : "")
                  << "\n";
    }
    void show(int id)
    {
        const Evidence &e = game.item(id);
        row(id);
        std::cout << "  " << utf8(e.source()) << " / " << utf8(e.analyze()) << "\n";
    }
    void scene()
    {
        const std::vector<std::vector<int>> groups = {{1, 3, 4, 5, 9}, {2, 7}, {6, 10, 8}, {0}, {7, 11}};
        for (;;)
        {
            std::cout << "\n01  PC-04 and deleted files     02  USB drive\n03  Camera archive           "
                         "   04  East door\n05  Cabinet and messages        00  Main menu\n";
            int place = number("Location > ", 5);
            if (!place)
                return;
            auto &ids = groups.at(place - 1);
            for (;;)
            {
                for (int i : ids)
                    row(i);
                int id = number("Exhibit number to inspect (0 back) > ", 12) - 1;
                if (id < 0)
                    break;
                if (std::find(ids.begin(), ids.end(), id) == ids.end())
                {
                    std::cout << "Choose an exhibit listed here.\n";
                    continue;
                }
                show(id);
                if (!game.evidence().has(id) && yes("Collect this exhibit?"))
                {
                    game.collect(id);
                    dirty = true;
                    std::cout << "Added to locker.\n";
                    conflict();
                }
            }
        }
    }
    void conflict()
    {
        if (game.conflict())
            std::cout << "[!] Sara's statement conflicts with CAM-03 at 01:52.\n";
    }
    void listPeople()
    {
        for (int i = 0; i < 5; i++)
        {
            auto &p = game.people[i];
            std::cout << i + 1 << "  " << utf8(p.name()) << " / " << utf8(p.role())
                      << (game.heard(i) ? "  [interviewed]" : "") << "\n";
        }
    }
    void interview()
    {
        for (;;)
        {
            listPeople();
            int i = number("Interview (0 back) > ", 5) - 1;
            if (i < 0)
                return;
            game.interview(i);
            dirty = true;
            std::cout << utf8(game.people[i].statement()) << "\n";
            conflict();
        }
    }
    void locker()
    {
        for (;;)
        {
            for (int i : game.timeline())
                row(i);
            int i = number("Review collected exhibit (0 back) > ", 12) - 1;
            if (i < 0)
                return;
            if (game.evidence().has(i))
                show(i);
            else
                std::cout << "Collect it first.\n";
        }
    }
    void links()
    {
        std::cout << "Hypotheses / select two nodes to add or remove a link.\n";
        for (int i = 0; i < 6; i++)
        {
            std::cout << i + 1 << "  " << utf8(game.nodes[i]) << "\n";
            for (int j = i + 1; j < 6; j++)
                if (game.links.test(game.linkIndex(i, j)))
                    std::cout << "    <-> " << utf8(game.nodes[j]) << "\n";
        }
        int a = number("First node (0 back) > ", 6);
        if (!a)
            return;
        int b = number("Second node (0 back) > ", 6);
        if (!b)
            return;
        int k = game.linkIndex(a - 1, b - 1);
        game.links.flip(k);
        dirty = true;
        std::cout << (game.links.test(k) ? "Hypothesis added." : "Hypothesis removed.") << "\n";
    }
    void verdict()
    {
        if (game.complete())
        {
            std::cout << utf8(game.rank()) << " / case already closed.\n";
            return;
        }
        listPeople();
        int person = number("Accuse (0 back) > ", 5);
        if (!person)
            return;
        game.choose(person - 1);
        dirty = true;
        std::cout << "Cite evidence of the operator, drive assignment and completed transfer.\n";
        for (;;)
        {
            for (int i : game.timeline())
                row(i);
            int i = number("Toggle EV number / 13 submit / 0 back > ", 13);
            if (i == 0)
                return;
            if (i == 13)
            {
                if (yes("Submit against " + utf8(game.people[person - 1].name()) + "?"))
                {
                    std::cout << utf8(game.submit()) << "\n";
                    return;
                }
            }
            else if (game.evidence().has(i - 1))
                game.cite(i - 1);
            else
                std::cout << "Only collected exhibits may be cited.\n";
        }
    }
    void writeFile(bool save)
    {
        auto filename = ask(save ? "New case filename (.vcase) > " : "New report filename (.txt) > ");
        if (filename.empty())
            return;
        auto path = std::filesystem::u8path(filename);
        if (!path.has_extension())
            path += save ? ".vcase" : ".txt";
        if (std::filesystem::exists(path))
            throw std::runtime_error("File exists. Choose a fresh name.");
        auto data = utf8(save ? game.save() : ReportGenerator::build(game));
        std::ofstream file(path, std::ios::binary);
        file << data;
        file.close();
        if (!file)
            throw std::runtime_error("Write failed. Check the destination.");
        std::cout << "Saved " << path.u8string() << " (plain text).\n";
        if (save)
            dirty = false;
    }
    void load()
    {
        auto name = ask("Case file including .vcase (blank cancels) > ");
        if (name.empty())
            return;
        std::ifstream in(std::filesystem::u8path(name), std::ios::binary);
        if (!in)
            throw std::runtime_error("Cannot open case file.");
        std::string data(100001, '\0');
        in.read(data.data(), data.size());
        if (in.bad() || in.gcount() > 100000)
            throw std::runtime_error("Invalid file or too large.");
        data.resize(in.gcount());
        if (dirty && !yes("Replace unsaved progress?"))
            return;
        game.load(Converter().from_bytes(data));
        dirty = false;
        std::cout << "Case loaded.\n";
    }
    void menu()
    {
        std::cout << "\n=========================================================\n"
                     "  F I N D C R I M E    /    001    THE MIDNIGHT BREACH\n"
                     "=========================================================\n"
                     "  Evidence "
                  << game.evidence().size() << "/12   Interviews " << game.interviewCount() << "/5   "
                  << utf8(game.rank()) << (dirty ? "  *" : "") << "\n";
        conflict();
        std::cout
            << "\n  1  Crime scene           6  Case notes\n  2  Interviews            7  Submit "
               "verdict\n  3  Evidence locker       8  Report / export\n  4  Replay timeline       9  "
               "Save investigation\n  5  Link analysis        10  Load investigation\n  0  Exit\n";
    }

  public:
    void run()
    {
        std::cout << "Nexora Technologies / 17 December 2026\nAt 02:34 someone copied 842 MB from "
                     "PC-04. Identify the operator.\n";
        for (;;)
            try
            {
                menu();
                switch (number("Choice > ", 10))
                {
                case 0:
                    if (!dirty || yes("Exit without saving changes?"))
                        return;
                    break;
                case 1:
                    scene();
                    break;
                case 2:
                    interview();
                    break;
                case 3:
                    locker();
                    break;
                case 4:
                    for (int i : game.timeline())
                    {
                        show(i);
                        if (ask("Enter for next event / 0 back > ") == "0")
                            break;
                    }
                    break;
                case 5:
                    links();
                    break;
                case 6: {
                    std::cout << utf8(game.notes) << "\n";
                    auto line = ask("Append a note (blank cancels) > ");
                    if (!line.empty())
                    {
                        auto updated = game.notes + Converter().from_bytes(line) + L"\r\n";
                        if (updated.size() > 12000)
                            throw std::runtime_error("Notes limit reached.");
                        game.notes = updated;
                        dirty = true;
                    }
                    break;
                }
                case 7:
                    verdict();
                    break;
                case 8:
                    std::cout << utf8(ReportGenerator::build(game)) << "\n";
                    if (yes("Export report?"))
                        writeFile(false);
                    break;
                case 9:
                    writeFile(true);
                    break;
                case 10:
                    load();
                    break;
                }
            }
            catch (const EndOfInput &)
            {
                return;
            }
            catch (const std::exception &e)
            {
                std::cout << "Error: " << e.what() << "\n";
            }
    }
};
} // namespace
int main(int argc, char **argv)
{
#ifdef _WIN32
    auto input = GetConsoleCP(), output = GetConsoleOutputCP();
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    bool plain = argc > 1 && std::string(argv[1]) == "--plain";
    while (!plain)
    {
        ledger::Desk::Exit result;
        {
            ledger::Terminal terminal;
            if (!terminal.ready())
            {
                plain = true;
                break;
            }
            result = terminal.play();
        }
        if (result != ledger::Desk::classic)
            break;
        ConsoleGame().run();
        if (!std::cin)
            break;
    }
    std::string line;
    while (plain)
    {
        std::cout << "\nF I N D C R I M E     /     CASE FILES\n\n1   The Black Ledger  /  Story "
                     "campaign\n2   Classic  /  The Midnight Breach\n0   Exit\n> ";
        if (!std::getline(std::cin, line) || line == "0")
            break;
        if (line == "2")
        {
            ConsoleGame app;
            app.run();
        }
        else if (line == "1")
        {
            ledger::Session session(ledger::Session::home());
            do
            {
                std::cout << "\n" << session.screen() << "\n> ";
                if (!std::getline(std::cin, line))
                    break;
            } while (session.submit(line));
        }
    }
#ifdef _WIN32
    if (input)
        SetConsoleCP(input);
    if (output)
        SetConsoleOutputCP(output);
#endif
}
