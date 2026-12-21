![FINDCRIME — The Midnight Breach. A transfer of 842 MB from PC-04 to VX-8821.](docs/case/title.svg)

# FINDCRIME

## Install from your terminal

### Windows graphical edition (PowerShell, Windows 10/11 x64)

```powershell
curl.exe -fLO https://github.com/Badarulnisa/findcrime/raw/main/demo/findcrime-windows-x64.zip
Expand-Archive .\findcrime-windows-x64.zip -DestinationPath .\findcrime-gui
.\findcrime-gui\findcrime.exe
```

### Windows console edition (PowerShell)

```powershell
curl.exe -fLO https://github.com/Badarulnisa/findcrime/raw/main/demo/findcrime-console-x64.zip
Expand-Archive .\findcrime-console-x64.zip -DestinationPath .\findcrime-cli
.\findcrime-cli\findcrime-console.exe
```

### Linux or macOS (console only)

Needs Git, CMake 3.16+ and a C++17 compiler.

```sh
git clone https://github.com/Badarulnisa/findcrime.git
cd findcrime
cmake -S . -B build
cmake --build build
./build/findcrime-console
```

The graphical edition uses Win32, so it is Windows only. The executables are unsigned.

## The Black Ledger · Five acts, one case

At 03:17 Zain finds a dismissal notice printed **before** the first incident report. Direct the inquiry through 20 connected chapters. Interview witnesses, challenge statements with records, solve forensic puzzles and decide which leads to protect. Ayesha can follow a lead while you work.

**[Windows console](demo/findcrime-console-x64.zip)** · **[Windows desktop](demo/findcrime-windows-x64.zip)** · [Controls](PLAY.txt) · [Game design](GAME_DESIGN.md) · [Architecture](ARCHITECTURE.md) · [Roadmap](DEVELOPMENT_ROADMAP.md) · [Decisions](DECISIONS.md) · [Writer spoilers](STORY_BIBLE.md)

Extract either ZIP. In the console choose **1**, or click **Story campaign** in the desktop toolbar. Both versions take typed commands. Choose **1** for Rookie. Read record **1**, question witness **7**, then enter `7 1`. Use `?` for help. Campaign saves and reports live in `%LOCALAPPDATA%\Vestige\Ledger`. Close one edition before continuing in the other.

**120 exhibits · 40 interview slots · 20 puzzles · 6 endings.** Continue a completed Act I save to begin chapter 5. Save a manual slot before trying another decision.

[Complete script and solutions — spoilers](FULL_SCRIPT.md) · [Implementation prompt](BUILD_PROMPT.md)

The original Classic exercise below shares some clues with the campaign. Play the campaign first to avoid spoilers.

## Classic · The Midnight Breach

**02:34 AM. A confidential archive just left Nexora’s finance office.** The audit log names Ali Khan’s account. Can you prove who was at the keyboard?

[**Play the case**](#choose-your-first-lead) · [Desktop preview](#desktop-preview) · [C++ output](#plain-text-output)　 ·　 [Console edition](#console-edition) · [Download GUI x64](https://github.com/Badarulnisa/findcrime/raw/refs/heads/main/demo/findcrime-windows-x64.zip)　 ·　 [USB Vault](#usb-vault)　 ·　 [C++ design](#inside-the-project)　 ·　 [Build](#build-and-test)

## Choose your first lead

Click a card to open its case file. Follow the links between locations, question the staff and submit a verdict. **Remember three exhibit numbers** as you go. You’ll need evidence of the operator, the device assignment and the completed transfer.

[<img src="docs/case/terminal.svg" width="32%" alt="01 — Read the PC-04 logs">](docs/case/logs.md) [<img src="docs/case/device.svg" width="32%" alt="02 — Trace the USB drive">](docs/case/drive.md) [<img src="docs/case/camera.svg" width="32%" alt="03 — Review CCTV footage">](docs/case/cctv.md)

**[01 · Workstation](docs/case/logs.md)**　 /　 **[02 · USB drive](docs/case/drive.md)**　 /　 **[03 · Cameras](docs/case/cctv.md)**

<details>
<summary><strong>Open floor plan</strong>　·　Two more search locations</summary>

![Finance floor plan with cabinet 05 at left and door 04 at right](docs/scene.svg)

[**04 · Check the east door**](docs/case/door.md)　 ·　 [**05 · Search the cabinet**](docs/case/cabinet.md)

</details>

<details>
<summary><strong>Request a hint</strong>　·　No suspect names</summary>

The login tells you which account was active. The camera tells you who was seated there. Follow the drive **serial number** between the transfer log and equipment register. An assigned drive letter can change.

</details>

> **[Enter the interview room →](docs/case/interviews.md)**　 ·　 **[Ready to accuse someone? →](docs/case/verdict.md)**

This short mystery runs through links and expandable files on GitHub. You keep track of your own clues. The [native C++17 game](#run-the-demo) tracks your investigation, saves progress, replays events and generates a case report.

---

## Desktop preview

FINDCRIME draws its Windows interface with **C++17, Win32 and GDI**. The desktop app runs offline without a browser or HTML.

### Main dashboard

The case opens with two records in the locker. Pick one of the five numbered locations on the floor plan or follow an event in the activity log.

[![FINDCRIME overview with the finance office floor plan, five inspection points and PC-04 activity log](docs/desktop/dashboard.png)](docs/desktop/dashboard.png)

### Animated walkthrough

Follow a USB clue from the crime scene to the verdict screen. The **19-second loop** also shows an interview, the link analysis board and the timeline.

[![Six-screen loop from the dashboard through the investigation to the verdict form](docs/desktop/walkthrough.gif)](docs/desktop/walkthrough.gif)

### Inside the investigation

| 01 · Inspect the USB record | 02 · Interview Ali Khan |
|:---|:---|
| [![The attached device record identifies VX-8821 on PC-04](docs/desktop/usb-record.png)](docs/desktop/usb-record.png) | [![Ali explains that he left his workstation signed in](docs/desktop/interview.png)](docs/desktop/interview.png) |
| Read the serial number before checking the equipment register. | Compare Ali’s statement with the time his session resumed. |

*Select a still to enlarge it. These Classic previews predate the Story campaign toolbar button and were rendered from the [C++ layout code](Desktop.cpp) using substitute fonts. Spacing may vary on Windows.*

## Console edition

Play the complete Midnight Breach investigation from the terminal. Classic uses [Investigation.hpp](Investigation.hpp) and .vcase saves. Story mode uses [Campaign.hpp](Campaign.hpp) and separate .ledger saves. The desktop edition also includes USB Vault, file inspection, the OSINT journal and case creator.

See [Install from your terminal](#install-from-your-terminal).

```text
Nexora Technologies / 17 December 2026
At 02:34 someone copied 842 MB from PC-04. Identify the operator.

=========================================================
  F I N D C R I M E    /    001    THE MIDNIGHT BREACH
=========================================================
  Evidence 2/12   Interviews 0/5   Open case

  1  Crime scene           6  Case notes
  2  Interviews            7  Submit verdict
  3  Evidence locker       8  Report / export
  4  Replay timeline       9  Save investigation
  5  Link analysis        10  Load investigation
  0  Exit
Choice >
```

Choose **2** at launch to reach the Classic menu shown above, then **1** to investigate. For a short presentation, choose **10** and enter `Rehearsal.vcase`. Select **9** to save progress under a new name. Choose **8** to print or export the report. Saves and reports are plaintext.

The console ZIP contains an unsigned Windows x64 build. It was cross-compiled with MinGW. The playthrough was tested on Linux. Windows runtime verification is pending.

SHA-256 of the console ZIP

```text
c3aa0abd213e75f8ddb027420262b1d9b2a12c78fefc4886067136a7552b228d
```

### Plain text output

Option 8 calls [`ReportGenerator::build`](Investigation.hpp). Here is the opening report.

[![Plain report showing the 02:10 session, 02:34 transfer and open case status](docs/desktop/report.svg)](docs/desktop/report.svg)

<details>
<summary><strong>Reproduce the output with C++17</strong></summary>

Save this standalone example as `Preview.cpp` beside `Investigation.hpp`. Compile it separately from the desktop and test programs.

```cpp
#include "Investigation.hpp"
#include <iostream>

int main() {
    Investigation investigation;
    std::wcout << ReportGenerator::build(investigation) << L'\n';
}
```

From Visual Studio Developer PowerShell, run

```powershell
cl /std:c++17 /EHsc Preview.cpp
.\Preview.exe
```

To see how collecting a new exhibit changes the report, add `investigation.collect(2);` before the output line. Index 2 adds **EV-03**, the USB attachment at 02:15, between the two opening records.

</details>

## Run the demo

These steps launch the graphical desktop edition.

1. Download the [demo ZIP](demo/findcrime-windows-x64.zip). If GitHub shows the file page, choose **Download raw file**.
2. Extract the ZIP and open **findcrime.exe** on Windows 10 or 11 x64.
3. Start fresh from **Overview**, or choose **Load case → Rehearsal.vcase** for a presentation with all records collected and the verdict still open.

The app runs offline. You only need a USB drive for the optional vault. The included executable is an unsigned student build. Review the source or build locally if you prefer. The case logic has automated tests. Windows GUI and physical USB behavior still need hands-on verification.

<details>
<summary><strong>Verify the downloaded ZIP in PowerShell</strong></summary>

Open PowerShell in the download folder and run the following command.

```powershell
Get-FileHash .\findcrime-windows-x64.zip -Algorithm SHA256
```

Expected SHA-256 for the packaged demo

```text
ed6d414284f7265a8c66e149703d429bd87b1ec3604a561ff1e69bbbb9a946a9
```

A matching hash checks that the downloaded bytes match this version. It does not authenticate the publisher.

</details>

## Explore the workstation

| Workspace | What to try |
|---|---|
| Overview and crime scene | Select one of five floor-plan markers. Inspect records, a recovered draft and staff messages. Camera evidence is presented as written observations. |
| Evidence locker | Review the original source and timestamp of each collected exhibit. Two records are already available at launch. |
| Interviews | Compare five employee statements against the records. The case has one programmed alibi contradiction. |
| Link analysis | Amber lines represent collected records. Select two nodes to add a green hypothesis. Select them again to remove it. |
| Timeline | Replay collected events across midnight or step through them manually. |
| Notes and verdict | Record your reasoning, choose a suspect and cite the supporting exhibits. The app checks the evidence IDs, leaving your written explanation for discussion. |
| Case report | Export a UTF-8 text report with findings, interviews, hypotheses, notes and case status. |
| Case creator | Draft a scenario and export it as text. The application plays one built-in case. |

**Save case** writes training progress, interviews, citations, connections and notes to a plaintext `.vcase` file. Use a new filename each time. File inspection history, research profiles and scenario drafts have separate exports. Export those before closing the app.

## Local investigation tools

<details>
<summary><strong>File inspector</strong> — Reproduce a hash comparison</summary>

1. Inspect [Midnight-Breach.txt](Midnight-Breach.txt). Choose **Compare with original** and select the same file to confirm a match.
2. Make a separate copy, change one character and save it. Compare that copy with the original. The content should differ.
3. Inspect the unchanged original again to see duplicate detection. Open **Activity log** or export the inspection report.

Files up to 50 MiB are read locally. Header checks recognize PDF, PNG, JPEG, GIF, ZIP containers and MZ binaries. Plain text may appear as **Unclassified**. A matching extension or hash does not certify that a file is safe. The activity list is a session record without tamper protection.

</details>

<details>
<summary><strong>OSINT journal</strong> — Find a shared organization</summary>

Paste one entry per line and choose **Find shared groups**.

```text
Ali Khan | Nexora | Staff directory | Finance
Sara Malik | Nexora | Equipment register | Operations
Bilal Shah | East Gate Services | Roster | Security
```

The journal matches the organization field after trimming spaces. Spelling and capitalization must match. Verify any relationship independently and export your notes before exiting.

</details>

## USB Vault

The integrated **USB Vault** opens from the top toolbar. It creates an encrypted copy of a file and monitors the selected USB key while the viewer is open.

```mermaid
flowchart TD
    A["Choose a report"] --> B["Seal a new .vst copy"]
    B --> C{"Windows profile and USB key match?"}
    C -->|No| D["Keep viewer locked"]
    C -->|Yes| E["Open read-only viewer"]
    E -->|Key removed or session locked| D
    E -->|Explicit restore| F["Write a plaintext copy"]
```

<details>
<summary><strong>Rehearse with a spare USB flash drive</strong></summary>

1. Use a spare USB drive that Windows assigns a drive letter. Registration writes a key file, so keep original evidence media separate.
2. Select **USB Vault → Refresh**. Check the letter and choose **Register key** once. The new file is named `VESTIGE-KEY.v1`.
3. Select **Seal a copy**. Choose the sample report or an exported case report. Save a new `.vst` file on your computer.
4. Select **Open vault** and open that copy. Safely eject the USB. Check that the viewer locks. Reconnect, refresh and reopen manually.
5. Test Windows session locking and sleep before a live presentation. Use **Restore copy** only when you intend to write unprotected bytes.

</details>

<details>
<summary><strong>Protection boundaries and recovery</strong></summary>

- Windows user-scoped DPAPI protects the copy using extra input from a 32-byte random USB key file and the volume serial. A copyable key and volume identifier do not provide hardware-backed authentication.
- Keep the Windows profile, computer, original USB volume and independent backups. Losing the key or reformatting the drive can prevent recovery.
- The viewer checks key presence about every 700 ms while responsive and handles Windows removal, session and power notifications. The viewer is the only window that locks. Originals, restored copies and the open investigation remain accessible.
- The vault accepts one nonempty file up to 16 MiB. It previews UTF-8 text up to 256 KiB. ZIP folders separately. Linux `.locked` files are incompatible.
- Do not commit key files, private case saves, reports or real evidence. Use fictional data for classroom demonstrations.

</details>

## Inside the project

Follow **EV-11** from the interface to the report. Marker 03 selects the cameras. The workstation passes zero-based index 10 to `collect()`. The locker sets a bit. Later, `timeline()` sorts the collected IDs and the report asks each evidence object to analyze itself.

```mermaid
classDiagram
    class Evidence {
        <<abstract>>
        +analyze() Text
    }
    Evidence <|-- LogEvidence
    Evidence <|-- CameraEvidence
    Evidence <|-- DocumentEvidence
    Investigation *-- EvidenceLocker
    Investigation *-- Suspect
    Investigation *-- Evidence
    ReportGenerator ..> Investigation
```

| OOP concept | Where to look | What it does |
|---|---|---|
| Abstraction and inheritance | [Evidence hierarchy](Investigation.hpp) | Three classes implement the same pure virtual operation. |
| Runtime polymorphism | [ReportGenerator](Investigation.hpp) | Calling `analyze()` through an evidence reference produces a frame observation, document extract or log interpretation. |
| Encapsulation | [Investigation](Investigation.hpp) | The case prevents citations for uncollected exhibits and validates save data. |
| Composition and ownership | [EvidenceLocker and Investigation](Investigation.hpp) | The case owns suspects, locker and dynamically allocated evidence through `unique_ptr`. |
| Operator overloading | [Evidence comparison](Investigation.hpp) | The less-than operator sorts fixed-width day and time values within the case month. |
| Static state | [Case counter](Investigation.hpp) | A process-local counter tracks solved cases. Repeating a verdict on a closed case leaves it unchanged. |
| Resource cleanup | [Vault classes](vault.hpp) | Destructors release Windows handles and clear sensitive buffers. |
| Windows events | [Desktop](Desktop.cpp) and [Vault window](VaultWindow.cpp) | Native Win32 and GDI handle drawing, file dialogs, clicks and USB events. |

## Build and test

<details>
<summary><strong>Windows desktop build with Visual Studio 2022</strong></summary>

Install the Desktop development with C++ workload, Windows SDK and CMake tools. Open Developer PowerShell in the repository root.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\findcrime.exe
```

[CMakeLists.txt](CMakeLists.txt) builds separate targets for the desktop, console and tests. Choose **findcrime-console** in Visual Studio for terminal play or **FINDCRIME** for the GUI. To compile only the terminal game from Developer PowerShell, run `cl /std:c++17 /EHsc Console.cpp /Fe:findcrime-console.exe` from the source directory.

</details>

<details>
<summary><strong>Console game and tests on Linux or macOS</strong></summary>

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/findcrime-console
```

[Tests.cpp](Tests.cpp) checks journal matching, node pairs, evidence rules, contradictions, verdicts, rank progression, chronology, reports and save validation. The Windows interface, hashing and USB notifications require separate testing.

</details>

## Project notes

Developed as a C++ OOP lab project by [Badarulnisa](https://github.com/Badarulnisa). The case, employees and company are fictional.

The Windows USB module adapts the workflow of [Muhammad Mubeen’s USB Hardware Lock](https://github.com/Muhammad-Mubeen045/USB-HARDWARE-LOCK). The [original MIT notice](LICENSE) is included.

[Return to the top](#findcrime)
