# Anatomy of a turn

Both editions present the same story, witness dialogue, board and saves.

```mermaid
flowchart TD
  Terminal["Terminal.hpp · keyboard and mouse"] --> Screen
  Window["StoryWindow.cpp · Windows GDI"] --> Screen
  Screen["Screen · layout, focus and hit testing"] --> Desk
  Desk["Desk · pages and investigation actions"] --> Session
  Session --> Campaign
  Session --> Files["Autosave, slots and reports"]
  Campaign --> Script["Story and LaterActs · 20 chapters"]
  Campaign --> Interviews["Interviews · goals and dialogue"]
  Campaign --> Progress["Evidence, decisions and notes"]
```

- **Screen** lays out a page in character cells. Each visible action has a click rectangle and a keyboard selection. The terminal draws cells with ANSI colors. Win32 paints the same layout in a double-buffered GDI window.
- **Desk** creates named actions for the current scene. It remembers which witness is speaking and which two sources are pinned. A comparison becomes a proposed finding only when the player chooses a theory. Screen position and unfiled pins are temporary.
- **Session** owns a Campaign, handles commands and catches storage exceptions. Redirected input and `--plain` preserve the original line interface.
- **Campaign** encapsulates the twenty progress entries, clock, difficulty, choices and notes. Each chapter tracks six records and two interviews. A bit mask carries choices into later scenes. The final resolution reads the route and selected discoveries.
- **Story.hpp** and **LaterActs.hpp** supply the chapters, records, key admissions, analysis tasks, supported findings and decisions. **Interviews.hpp** supplies each chapter's question, source list, method, roles and exhibit-specific dialogue. Each witness has one key follow-up and five other reactions.
- **Investigation.hpp** runs the independent Classic case. Evidence subclasses implement the pure virtual analyze function. **Desktop.cpp** hosts its forensic tools. **VaultWindow.cpp** and **vault.hpp** handle optional sealing of a separately exported report.

## Demonstrate one interaction

Show Ali the lobby frame. Screen maps the click to a button. Desk passes the witness and exhibit to Session. Campaign checks that Zain inspected the record, then returns Ali's response about the limits of the camera. Show Ali the PC session instead. Campaign records a revised statement, advances story time and lets Session save. Close the game and resume. Ali's correction remains in the report.

## Persistence and tests

Keep one edition open at a time. The original save paths are `%LOCALAPPDATA%\Vestige\Ledger` on Windows and `~/.vestige/ledger` elsewhere. Slot 0 is the autosave. Slots 1 through 3 are manual. LEDGER1 saves load at their original chapter or at chapter 5 after completing Act I. New saves use LEDGER2. Classic uses its own .vcase format.

- **DeskTests.cpp** plays all chapters using click targets at three layouts, checks every witness and record pairing, exercises invalid submissions, notes, saves and report export.
- **CampaignTests.cpp** covers eight routes in three difficulties, six endings, migration, invalid saves and report round trips.
- **ConsoleTest.cmake** and **Tests.cpp** cover the original Classic game.
