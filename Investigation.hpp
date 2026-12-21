#pragma once
#include <algorithm>
#include <array>
#include <bitset>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using Text = std::wstring;
inline Text num(int i)
{
    return std::to_wstring(i);
}
inline Text two(int i)
{
    return (i < 10 ? L"0" : L"") + num(i);
}
class Evidence
{
    Text timestamp, subject, origin;

  public:
    Evidence(Text t, Text s, Text o) : timestamp(t), subject(s), origin(o)
    {
    }
    virtual ~Evidence() = default;
    const Text &time() const
    {
        return timestamp;
    }
    const Text &title() const
    {
        return subject;
    }
    const Text &source() const
    {
        return origin;
    }
    virtual Text analyze() const = 0;
    bool operator<(const Evidence &other) const
    {
        return timestamp < other.timestamp;
    }
};
class LogEvidence final : public Evidence
{
    Text record, interpretation;

  public:
    LogEvidence(Text t, Text s, Text o, Text r, Text i) : Evidence(t, s, o), record(r), interpretation(i)
    {
    }
    Text analyze() const override
    {
        return L"AUDIT RECORD    /    " + record + L"\n\n" + interpretation;
    }
};
class CameraEvidence final : public Evidence
{
    int frame;
    Text observation;

  public:
    CameraEvidence(Text t, Text s, Text o, int f, Text detail)
        : Evidence(t, s, o), frame(f), observation(detail)
    {
    }
    Text analyze() const override
    {
        return L"FRAME " + num(frame) + L"    /    " + source() + L"\n\n" + observation;
    }
};
class DocumentEvidence final : public Evidence
{
    Text contents;
    bool deleted;

  public:
    DocumentEvidence(Text t, Text s, Text o, Text body, bool recovered = false)
        : Evidence(t, s, o), contents(body), deleted(recovered)
    {
    }
    Text analyze() const override
    {
        return Text(deleted ? L"RECOVERED FRAGMENT" : L"DOCUMENT EXTRACT") + L"\n\n" + contents;
    }
};
class Suspect
{
    Text fullName, job, alibi, motive;

  public:
    Suspect(Text n, Text j, Text a, Text m) : fullName(n), job(j), alibi(a), motive(m)
    {
    }
    Text name() const
    {
        return fullName;
    }
    Text role() const
    {
        return job;
    }
    Text statement() const
    {
        return L"\"" + alibi + L"\"\n\nBackground    /    " + motive;
    }
};
class EvidenceLocker
{
    std::bitset<12> found;

  public:
    void add(int id)
    {
        found.set(id);
    }
    bool has(int id) const
    {
        return found.test(id);
    }
    int size() const
    {
        return int(found.count());
    }
    unsigned long mask() const
    {
        return found.to_ulong();
    }
};
class ResearchJournal
{
  public:
    static Text sharedOrganizations(const Text &journal)
    {
        std::wistringstream lines(journal);
        Text row, result;
        std::vector<std::pair<Text, Text>> profiles;
        auto trim = [](Text s) -> Text {
            auto start = s.find_first_not_of(L" \t\r");
            if (start == Text::npos)
                return {};
            return s.substr(start, s.find_last_not_of(L" \t\r") - start + 1);
        };
        while (std::getline(lines, row))
        {
            std::wistringstream fields(row);
            Text name, org;
            if (!std::getline(fields, name, L'|') || !std::getline(fields, org, L'|'))
                continue;
            name = trim(name);
            org = trim(org);
            if (name.empty() || org.empty())
                continue;
            for (auto &p : profiles)
                if (p.second == org && p.first != name)
                {
                    result += org + L"    /    " + p.first + L" + " + name + L"\n";
                    break;
                }
            profiles.emplace_back(name, org);
        }
        return result.empty() ? L"No matching organizations. Use the same spelling and case." : result;
    }
};
class Investigation
{
    std::vector<std::unique_ptr<Evidence>> items;
    EvidenceLocker locker;
    std::bitset<5> interviews;
    std::bitset<12> exhibits;
    int accused = -1;
    bool closed = false;
    inline static int solved = 0;
    template <class T, class... A> void add(A... args)
    {
        items.push_back(std::make_unique<T>(args...));
    }

  public:
    const std::array<Suspect, 5> people{
        {{L"Ali Khan", L"Financial analyst", L"I left before midnight. I forgot to sign out of PC-04.",
          L"Responsible for securing the archive."},
         {L"Sara Malik", L"Operations manager", L"I went home at nine and never came back.",
          L"Her position was under review after the acquisition."},
         {L"Hamza Raza", L"IT administrator",
          L"I was on remote support. Check whether that session was local.",
          L"Had administrator privileges on all finance machines."},
         {L"Zoya Ahmed", L"Finance executive", L"Yes, Ali and I argued. I still left at eight.",
          L"Opposed the planned acquisition."},
         {L"Bilal Shah", L"Security officer",
          L"I covered the west gate. The east entrance was unattended.",
          L"Faced a disciplinary review for an earlier lapse."}}};
    inline static const Text nodes[6] = {L"Ali Khan", L"PC-04",   L"Sara Malik",
                                         L"VX-8821",  L"Archive", L"CAM-03"};
    static int linkIndex(int a, int b)
    {
        if (a > b)
            std::swap(a, b);
        if (a < 0 || b > 5 || a == b)
            throw std::invalid_argument("Choose two different nodes.");
        return a * (11 - a) / 2 + (b - a - 1);
    }
    Text notes;
    std::bitset<15> links;
    Investigation()
    {
        add<LogEvidence>(L"17 01:45", L"East door entry", L"DOOR-01", L"S-02 / GRANTED",
                         L"Badge S-02 belongs to Sara. A badge can be borrowed.");
        add<LogEvidence>(
            L"17 02:10", L"Local session resumed", L"PC-04", L"ALI.K / LOCAL",
            L"Ali's account was in use. The log cannot identify the person at the keyboard.");
        add<LogEvidence>(L"17 02:15", L"USB attached", L"PC-04", L"VX-8821 / E:",
                         L"Match this serial with the equipment register.");
        add<LogEvidence>(L"17 02:21", L"Archive opened", L"FILE AUDIT", L"ACQUISITION.ZIP",
                         L"Restricted finance archive opened under ALI.K.");
        add<LogEvidence>(L"17 02:34", L"Transfer completed", L"FILE AUDIT", L"842 MB / PC-04 > VX-8821",
                         L"The acquisition archive was copied to external drive VX-8821.");
        add<LogEvidence>(L"17 02:40", L"System shutdown", L"PC-04", L"NORMAL SHUTDOWN",
                         L"Six minutes elapsed between transfer and shutdown.");
        add<CameraEvidence>(
            L"17 01:52", L"East corridor", L"CAM-03", 1934,
            L"Sara Malik enters the finance office alone. Compare her interview with the timestamp.");
        add<DocumentEvidence>(
            L"16 18:30", L"Equipment register", L"INVENTORY",
            L"USB VX-8821 issued to Sara Malik. No return recorded before the breach.");
        add<CameraEvidence>(
            L"16 23:58", L"Lobby departure", L"CAM-01", 810,
            L"Ali leaves the building shortly before midnight. This camera covers only the lobby.");
        add<DocumentEvidence>(L"17 02:32", L"Deleted draft", L"PC-04",
                              L"The files are on the drive. I will bring it tomorrow. [Author unknown]",
                              true);
        add<CameraEvidence>(L"17 02:33", L"Office workstation", L"CAM-04", 2771,
                            L"Sara is seated at PC-04 with the acquisition transfer dialog open. No "
                            L"other person is visible.");
        add<DocumentEvidence>(
            L"16 20:10", L"Staff message", L"MESSAGES",
            L"Management to Sara: Your position will be eliminated if the acquisition proceeds.");
        collect(1);
        collect(4);
    }
    const Evidence &item(int i) const
    {
        return *items.at(i);
    }
    const EvidenceLocker &evidence() const
    {
        return locker;
    }
    void collect(int i)
    {
        locker.add(i);
    }
    void interview(int i)
    {
        interviews.set(i);
    }
    bool heard(int i) const
    {
        return interviews.test(i);
    }
    int interviewCount() const
    {
        return int(interviews.count());
    }
    bool conflict() const
    {
        return heard(1) && locker.has(6);
    }
    std::vector<int> timeline() const
    {
        std::vector<int> result;
        for (int i = 0; i < 12; i++)
            if (locker.has(i))
                result.push_back(i);
        std::sort(result.begin(), result.end(), [this](int a, int b) { return item(a) < item(b); });
        return result;
    }
    void cite(int i)
    {
        if (!locker.has(i))
            throw std::logic_error("Collect this record before citing it.");
        if (!closed)
            exhibits.flip(i);
    }
    bool cited(int i) const
    {
        return exhibits.test(i);
    }
    void choose(int i)
    {
        if (!closed)
        {
            people.at(i);
            accused = i;
        }
    }
    int selection() const
    {
        return accused;
    }
    bool complete() const
    {
        return closed;
    }
    static int casesSolved()
    {
        return solved;
    }
    Text rank() const
    {
        return !closed                                   ? L"Open case"
               : locker.size() == 12 && interviews.all() ? L"Lead investigator"
                                                         : L"Detective";
    }
    Text submit()
    {
        if (closed)
            return rank();
        if (accused < 0 || exhibits.count() < 3)
            return L"Choose a suspect and at least three collected exhibits.";
        if (accused != 1 || !cited(10) || !cited(7) || !cited(4))
            return L"Review required. Connect the person at PC-04, the device assignment and the "
                   L"completed transfer.";
        closed = true;
        ++solved;
        return L"Case solved. Sara was at PC-04 during the transfer to her assigned drive. Rank: " +
               rank();
    }
    Text save() const
    {
        return L"VESTIGE1 " + num(locker.mask()) + L" " + num(interviews.to_ulong()) + L" " +
               num(exhibits.to_ulong()) + L" " + num(accused) + L" " + num(closed) + L" " +
               num(links.to_ulong()) + L"\n" + notes;
    }
    void load(const Text &data)
    {
        std::wistringstream in(data);
        Text magic;
        int a, b, c, d, e, f;
        if (!(in >> magic >> a >> b >> c >> d >> e >> f) || magic != L"VESTIGE1" || in.get() != L'\n' ||
            a < 0 || a > 4095 || (a & 18) != 18 || b < 0 || b > 31 || c < 0 || (c & ~a) || d < -1 ||
            d >= 5 || e < 0 || e > 1 || f < 0 || f > 32767 || (e && (d != 1 || (c & 1168) != 1168)))
            throw std::runtime_error("Invalid case save.");
        Text body = data.substr(data.find(L'\n') + 1);
        if (body.size() > 12000)
            throw std::runtime_error("Notes too long.");
        locker = EvidenceLocker();
        for (int i = 0; i < 12; i++)
            if (a & (1 << i))
                collect(i);
        interviews = b;
        exhibits = c;
        accused = d;
        closed = e;
        links = f;
        notes = body;
    }
};
class ReportGenerator
{
  public:
    static Text build(const Investigation &c)
    {
        Text out = L"FINDCRIME    /    001    /    THE MIDNIGHT BREACH\nNexora Technologies   |   "
                   L"December 2026   |   Fictional exercise\n\n";
        for (int i : c.timeline())
        {
            auto &e = c.item(i);
            out += e.time() + L"    EV-" + two(i + 1) + L"    " + e.title() +
                   (c.cited(i) ? L"  [CITED]" : L"") + L"\n" + e.analyze() + L"\n\n";
        }
        for (int i = 0; i < 5; i++)
            if (c.heard(i))
                out += c.people[i].name() + L"\n" + c.people[i].statement() + L"\n\n";
        if (c.conflict())
            out += L"Contradiction: Sara's account conflicts with CAM-03.\n";
        if (c.links.any())
        {
            out += L"\nInvestigator hypotheses (unverified)\n";
            for (int i = 0; i < 6; i++)
                for (int j = i + 1; j < 6; j++)
                    if (c.links.test(c.linkIndex(i, j)))
                        out += c.nodes[i] + L" <-> " + c.nodes[j] + L"\n";
        }
        if (c.complete())
            out += L"Verdict: Sara Malik.\n";
        return out + L"Status: " + c.rank() + L"\n\nNotes\n" + c.notes;
    }
};
