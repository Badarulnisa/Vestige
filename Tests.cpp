#include "Investigation.hpp"
#include <cassert>
#include <iostream>
int main()
{
    assert(ResearchJournal::sharedOrganizations(L"Ali | ABC | source\r\nSara | ABC | note")
               .find(L"Ali + Sara") != Text::npos);
    std::bitset<15> pairs;
    for (int i = 0; i < 6; i++)
        for (int j = i + 1; j < 6; j++)
            pairs.set(Investigation::linkIndex(j, i));
    assert(pairs.all());
    Investigation c;
    assert(!c.conflict() && c.evidence().size() == 2);
    bool rejected = false;
    try
    {
        c.cite(0);
    }
    catch (const std::logic_error &)
    {
        rejected = true;
    }
    assert(rejected);
    c.interview(1);
    assert(!c.conflict());
    c.collect(6);
    assert(c.conflict());
    c.choose(1);
    c.submit();
    assert(!c.complete());
    for (int i : {4, 7, 10})
    {
        c.collect(i);
        c.cite(i);
    }
    c.choose(0);
    c.submit();
    assert(!c.complete());
    c.choose(1);
    c.submit();
    c.submit();
    assert(c.complete() && Investigation::casesSolved() == 1);
    c.notes = L"Proof\nLine two";
    c.links.set(3);
    Investigation restored;
    restored.load(c.save());
    assert(restored.save() == c.save());
    assert(restored.rank() == L"Detective");
    for (int i = 0; i < 12; i++)
        restored.collect(i);
    for (int i = 0; i < 5; i++)
        restored.interview(i);
    assert(restored.rank() == L"Lead investigator");
    assert(restored.timeline() == std::vector<int>({7, 11, 8, 0, 6, 1, 2, 3, 9, 10, 4, 5}));
    assert(ReportGenerator::build(restored).find(L"RECOVERED") != Text::npos);
    for (auto s : {L"bad", L"VESTIGE1 18 0 0 1 1 0\n", L"VESTIGE1 18 0 16 8 0 0\n"})
    {
        try
        {
            restored.load(s);
            assert(false);
        }
        catch (const std::runtime_error &)
        {
        }
    }
    std::cout << "Case engine checks passed\n";
}
