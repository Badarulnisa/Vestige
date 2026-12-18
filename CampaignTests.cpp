#include "Campaign.hpp"
#include <iostream>
#include <set>
using ledger::Campaign;
void check(bool v)
{
    if (!v)
        throw std::runtime_error("Campaign regression");
}
int main()
{
    std::set<std::string> endings;
    for (int mode = 0; mode < 3; mode++)
        for (int path : {0, ~0, ~(1 << 18), ~((1 << 6) | (1 << 13)), ~((1 << 1) | (1 << 15)), ~(1 << 11),
                         0xaaaaa, 0x55555})
        {
            Campaign game(mode);
            for (int ch = 0; ch < 20; ch++)
            {
                auto c = game.current();
                check(game.chapter() == ch);
                check(!game.controls().empty());
                if (ch == 4)
                {
                    auto old = game.save();
                    old[6] = '1';
                    size_t cut = 0;
                    for (int line = 0; line < 5; line++)
                        cut = old.find('\n', cut) + 1;
                    auto legacy = Campaign::load(old.substr(0, cut) + "prior note\n");
                    check(legacy.chapter() == 4 &&
                          legacy.report().find("prior note") != std::string::npos);
                }
                check(game.turn("D 1").find("first") != std::string::npos);
                check(game.turn("H").find("Ayesha") != std::string::npos);
                if (mode == 2)
                    check(game.turn("H").find("allowance") != std::string::npos);
                game.turn("A");
                game.turn("1");
                check(game.turn("2").find("PHONE") != std::string::npos);
                for (int i = 3; i <= 6; i++)
                    game.turn(std::to_string(i));
                game.turn("7");
                check(game.turn("7 " + std::to_string(c.people[0].proof)).find("FOLLOW-UP") !=
                      std::string::npos);
                game.turn("8");
                game.turn("8 " + std::to_string(c.people[1].proof));
                check(game.turn("P wrong").find("Recheck") != std::string::npos);
                game.turn("P " + c.answer);
                game.turn("N a test");
                check(game.turn("F 1 1 1").find("different") != std::string::npos);
                check(game.turn("F 9 1 2").find("Review required") != std::string::npos);
                auto message = game.turn("F " + std::to_string(c.finding) + " " + std::to_string(c.b) +
                                         " " + std::to_string(c.a));
                check(message.find("ACCEPTED") != std::string::npos);
                auto backup = Campaign::load(game.save());
                check(backup.report() == game.report());
                game = backup;
                game.turn(path & (1 << ch) ? "D 1" : "D 2");
                game = Campaign::load(game.save());
            }
            check(game.done());
            endings.insert(game.ending());
            check(game.report().find("Ch 20 / a test") != std::string::npos);
        }
    check(endings.size() == 6);
    for (auto s : {"bad", "LEDGER1 7 0 1 0", "LEDGER1 1 0 2 1\n0 0 0 0 0 0 0 0"})
    {
        bool invalid = false;
        try
        {
            Campaign::load(s);
        }
        catch (const std::runtime_error &)
        {
            invalid = true;
        }
        check(invalid);
    }
    std::cout << "24 complete runs, six epilogues, Act I migration, invalid saves rejected\n";
}
