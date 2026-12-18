# Anatomy of a turn

Both programs link the same campaign headers. The desktop opens a dedicated text window alongside the original dashboard.

```mermaid
flowchart TD
  Console[Console.cpp] --> Session
  Window[StoryWindow.cpp] --> Session
  Session --> Campaign
  Session --> Files[Autosave and manual slots]
  Campaign --> Chapter[Story.hpp]
  Campaign --> Progress[Twenty chapter records]
  Campaign --> Report[Training report]
```

- **Session.hpp** handles the difficulty menu, input routing, save slots and exports. It owns one Campaign. It catches storage exceptions and displays them to the player.
- **Campaign.hpp** keeps choices, clock, notes and Progress private. Each chapter tracks six record bits and two bits each for conversations and successful challenges. The current part selects a Chapter. The choice flags select conditional text.
- **Story.hpp and LaterActs.hpp** supplies authored records, witness responses, puzzles, supported findings and choices. The chapter data is shared by both interfaces.
- **Investigation.hpp** runs Classic separately. Evidence subclasses implement the pure virtual analyze function. The campaign uses composition and value objects. It does not require a second inheritance hierarchy.
- **StoryWindow.cpp** uses native Windows controls. VaultWindow.cpp and vault.hpp remain the desktop protection layer. The player explicitly selects an exported report to seal.
- **CampaignTests.cpp** traverses eight routes covering all six endings across three modes. ConsoleTest.cmake checks the original interactive case. Tests.cpp exercises the original case model.

## Presentation trace

Read record 1. Interview witness 7. Enter `7 1`. Session passes the command to Campaign, which checks the record and witness bits, compares the witness's required exhibit, unlocks a new reply and advances story time. Session writes an autosave. Switching frontends after closing the game and choosing Continue reconstructs that state from disk.

## Storage

Windows uses the current user's LocalAppData folder under Vestige/Ledger. Other systems use ~/.vestige/ledger. Saves use LEDGER2. Older LEDGER1 saves load at their original chapter or at chapter 5 after completing Act I. Slot 0 is the autosave. Slots 1 through 3 are manual snapshots. Exports are numbered text files. The original .vcase format applies to Classic only. Use one campaign session at a time. Both frontends share save slots.
