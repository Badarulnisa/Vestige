#pragma once
#include "Campaign.hpp"
#include <iostream>
#include <cstdlib>
namespace ledger
{
class Session
{
    fs::path directory;
    Campaign campaign;
    bool active = false;
    string message;
    fs::path slot(int id) const
    {
        return directory / ("slot" + to_string(id) + ".ledger");
    }
    void persist(int id)
    {
        fs::create_directories(directory);
        auto path = slot(id), temp = path;
        temp += ".tmp";
        std::ofstream f(temp, std::ios::binary);
        f << campaign.save();
        f.close();
        if (!f)
            throw std::runtime_error("Cannot write save file.");
        fs::rename(temp, path);
    }

  public:
    explicit Session(fs::path folder) : directory(std::move(folder))
    {
    }
    static fs::path home()
    {
#ifdef _WIN32
        if (auto dir = _wgetenv(L"LOCALAPPDATA"))
            return fs::path(dir) / "Vestige" / "Ledger";
#else
        if (auto dir = std::getenv("HOME"))
            return fs::path(dir) / ".vestige" / "ledger";
#endif
        return fs::current_path() / "Ledger";
    }
    const Campaign &game() const
    {
        return campaign;
    }
    const string &response() const
    {
        return message;
    }
    bool playing() const
    {
        return active;
    }
    bool saved(int id) const
    {
        std::error_code ec;
        return fs::is_regular_file(slot(id), ec);
    }
    string screen() const
    {
        if (!active)
            return "F I N D C R I M E    /    THE BLACK LEDGER\nACTS I-V  /  20 CHAPTERS  /  ONE "
                   "INVESTIGATION\n\n1   New / "
                   "Rookie      Unlimited hints\n2   New / Detective   Two hints per chapter\n3   New / "
                   "Expert      One hint per chapter\n4   Continue autosave\n5   Load slot 1\n6   Load "
                   "slot 2\n7   Load slot 3\n0   Back\n\nNew games replace the campaign autosave. S 1, "
                   "S 2 or S 3 saves a separate slot.\n" +
                   message;
        return campaign.status() + "\n-------------------------------------------------------------\n" +
               message + "\n-------------------------------------------------------------\n" +
               campaign.controls();
    }
    bool submit(string s)
    {
        if (s == "0")
        {
            if (!active)
                return false;
            active = false;
            message.clear();
            return true;
        }
        try
        {
            if (!active)
            {
                if (s.size() != 1 || s[0] < '1' || s[0] > '7')
                {
                    message = "Choose 0 through 7.";
                    return true;
                }
                int choice = s[0] - '0';
                if (choice <= 3)
                    campaign = Campaign(choice - 1);
                else
                {
                    auto p = slot(choice - 4);
                    if (!fs::exists(p) || fs::file_size(p) > 16000)
                        throw std::runtime_error("No valid save in this slot.");
                    std::ifstream f(p, std::ios::binary);
                    campaign = Campaign::load(string(std::istreambuf_iterator<char>(f), {}));
                }
                active = true;
                message = campaign.turn("B");
                persist(0);
            }
            else if (s.size() == 3 && (s[0] == 's' || s[0] == 'S') && s[1] == ' ' && s[2] >= '1' &&
                     s[2] <= '3')
            {
                persist(s[2] - '0');
                message = "Manual save written to " + slot(s[2] - '0').u8string();
            }
            else if (s == "e" || s == "E")
            {
                fs::create_directories(directory);
                int n = 1;
                fs::path path;
                do
                {
                    path = directory / ("Report-" + to_string(n++) + ".txt");
                } while (fs::exists(path));
                std::ofstream f(path, std::ios::binary);
                f << campaign.report();
                f.close();
                if (!f)
                    throw std::runtime_error("Report export failed.");
                message = "Plaintext report saved to " + path.u8string() +
                          "\nTo protect a copy, use desktop USB Vault > Seal a copy.";
            }
            else
            {
                message = campaign.turn(s);
                persist(0);
            }
        }
        catch (const std::exception &e)
        {
            message = string("Storage error: ") + e.what() +
                      "\nCheck your save folder. Changes may be unsaved.";
        }
        return true;
    }
};
} // namespace ledger
