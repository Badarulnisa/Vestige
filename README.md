# FindCrime · The Black Ledger

**03:17 AM, Lahore.** There's a dismissal letter in the printer. It names Ali Khan. Seven minutes after the letter went to print, the night guard made what he says was the first report of the theft.

You play **Zain Mirza**, the investigator called to Nexora Technologies. A restricted archive left PC-04 at 02:34 under Ali's account. Your partner Ayesha has bought you some time with HR. **Can you prove how the file left before they fire him?**

[**Play in the console · Windows x64**](https://github.com/Badarulnisa/findcrime/raw/refs/heads/main/demo/findcrime-console-x64.zip)　·　[**Play in a window · Windows x64**](https://github.com/Badarulnisa/findcrime/raw/refs/heads/main/demo/findcrime-windows-x64.zip)　·　[Controls](PLAY.txt)　·　[Build from source](#build-and-test)

![The investigation desk, showing the question, Zain's briefing and the next move](docs/campaign/briefing.png)

## Play now

### [▶ Play the graphical version in your browser](https://badarulnisa.github.io/findcrime/)

No download or install. The USB Vault and Classic investigation need the downloads below.

On Windows x64, open **PowerShell**, press the copy button at the top right of one block, paste it and press Enter. It downloads the game and starts it. No compiler needed.

### Terminal version

```powershell
$dir = "$HOME\Downloads\FindCrime-Console"
Invoke-WebRequest "https://github.com/Badarulnisa/findcrime/raw/refs/heads/main/demo/findcrime-console-x64.zip" -OutFile "$dir.zip" -UseBasicParsing
Expand-Archive "$dir.zip" -DestinationPath $dir -Force
& "$dir\findcrime-console.exe"
```

### Graphical version

```powershell
$dir = "$HOME\Downloads\FindCrime-Desktop"
Invoke-WebRequest "https://github.com/Badarulnisa/findcrime/raw/refs/heads/main/demo/findcrime-windows-x64.zip" -OutFile "$dir.zip" -UseBasicParsing
Expand-Archive "$dir.zip" -DestinationPath $dir -Force
& "$dir\findcrime.exe"
```

Prefer clicking? Download the [terminal ZIP](https://github.com/Badarulnisa/findcrime/raw/refs/heads/main/demo/findcrime-console-x64.zip) or the [graphical ZIP](https://github.com/Badarulnisa/findcrime/raw/refs/heads/main/demo/findcrime-windows-x64.zip), extract it and open the `.exe`. These are unsigned student builds, so Windows may show a warning.

### Linux or macOS (terminal version)

Needs Git, CMake and a C++17 compiler.

```sh
git clone https://github.com/Badarulnisa/findcrime.git
cd findcrime
cmake -S . -B build
cmake --build build
./build/findcrime-console
```

## Start the investigation

1. **Extract** the Windows ZIP. Open `findcrime-console.exe` or `findcrime.exe`. Both open the campaign. You can run the downloads without installing a compiler.
2. Choose **Start a new case → Rookie** for unlimited hints. The question at the top stays with you. The line above the controls suggests your next move.
3. Choose **Inspect the scene**. Open a card, then question a witness. Show them a record to test their account. Even an unconvincing exhibit can give you a lead.
4. Use **Analysis bench** to check a detail in the records. Choose **Compare records** to pin two clues together. Pick a theory and read both sources before you file.
5. After the finding, decide what to preserve or who to trust. The next scene remembers your choice.

![Six clickable sources on the finance floor in the console game](docs/campaign/scene.png)

### Try the interview here

Ali says he signed out before going downstairs. You can show him the lobby footage or the PC session. **Which would test what he said?**

<details>
<summary>Show the lobby camera · 23:58</summary>

Ali recognizes the blue folder under his arm. He points out that the camera can show him leaving the building. There's no view of his keyboard. What would his computer record if he left his work open?

</details>

<details>
<summary>Show PC-04's session record · 02:10</summary>

The account resumed at the keyboard without a new sign-in. Ali looks down. The printer had frozen and he went for help, expecting to be gone for a minute. He changes his statement. You still have to establish where the archive went.

</details>

<details>
<summary>Watch the interview in the C++ console · contains a chapter one clue</summary>

![Captured console play from the opening to the first revised statement](docs/campaign/interview.gif)

These images render the actual terminal output from a 108 by 32 session. The Windows desktop draws the same investigation using Win32 and GDI.

</details>

## Controls

| You want to | How to do it |
|---|---|
| Select an action | Click it, or use the arrow keys and Enter |
| Read a longer record | Page Up, Page Down or the wheel over the text |
| Go back | Escape or the lower-right control |
| Answer a puzzle or write a note | Type at the green bar and press Enter |
| Get unstuck | Ask for a hint or assign Ayesha a lead while you work |
| Keep a branch to replay | Case files & saves → choose one of three slots |
| Read or export a report | Case files & saves → Read case report or Export report |

One offline story spans **five acts, twenty chapters and six endings**. You can read at your own pace. The clock advances with investigative actions. Each chapter has six records, two interviews, one technical question and a decision. The investigation will move from a missing file to a message displayed under a familiar name. Who actually pressed Send?

### Returning players

The campaign still reads older saves under `%LOCALAPPDATA%\Vestige\Ledger` on Windows and `~/.vestige/ledger` on Linux. Close one edition before switching. Reports and saves are plain text. For the original line interface run `.\findcrime-console.exe --plain`. Use Windows Terminal if your IDE's output pane only accepts line input. The interactive console needs at least 68 columns and 20 rows.

The two ZIPs contain unsigned student builds. The campaign, layouts and terminal playthrough were tested on Linux. Windows interaction and physical USB behavior still need verification on a Windows machine.

<details>
<summary>Verify a downloaded ZIP in PowerShell</summary>

Run `Get-FileHash -Algorithm SHA256 .\findcrime-console-x64.zip` from the download folder, substituting the desktop filename if needed.

| Package | SHA-256 |
|---|---|
| Console | `e91b8d7bb4bc5b40ac8a6bd9bf17c31ce33682640346af02cac07c644277c55c` |
| Desktop | `b12d92ed632175d8184f8bfd56feac68f19f9e5af36c942a84b0b4e36a3de5b6` |

</details>

## The C++ project

A shared C++17 controller creates each scene. The console processes live keyboard and mouse input. The desktop paints a native Win32 window. Neither requires a browser, a game engine, a subscription or an API key.

| Source | What to show in an OOP lab |
|---|---|
| [Desk.hpp](Desk.hpp) and [Screen.hpp](Screen.hpp) | How a click becomes an investigation action, with shared layout and focus |
| [Session.hpp](Session.hpp) and [Campaign.hpp](Campaign.hpp) | Composition, private progress, decision history, file handling and exceptions |
| [Interviews.hpp](Interviews.hpp) | 40 interviews, each with five contextual responses and a pivotal exchange in the chapter data |
| [Story.hpp](Story.hpp) and [LaterActs.hpp](LaterActs.hpp) | How evidence, choices and later scenes are connected |
| [Investigation.hpp](Investigation.hpp) | Classic's abstract evidence type, derived classes and polymorphic analysis |
| [DeskTests.cpp](DeskTests.cpp) and [CampaignTests.cpp](CampaignTests.cpp) | Click-through checks, all 240 exhibit exchanges, 24 campaign runs and all six endings |

[Architecture](ARCHITECTURE.md) · [Game design](GAME_DESIGN.md) · [Viva notes](OOP-VIVA.txt) · [Full script with spoilers](FULL_SCRIPT.md)

## Run the demo

Both downloads above start with **The Black Ledger**. For the shorter **Midnight Breach** exercise, select **Classic investigation** in the console or **Classic & forensic tools** in the desktop edition. Classic uses a separate case and its own `.vcase` files. The rest of this section covers Classic.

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

## Classic desktop preview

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

Open **USB Vault** from the title screen, the case files or the Classic toolbar. It creates an encrypted copy of a file and monitors the selected USB key while the viewer is open.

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

[CMakeLists.txt](CMakeLists.txt) builds separate targets for the desktop, console and tests. Choose **findcrime-console** in Visual Studio for terminal play or **findcrime** for the GUI. To compile only the terminal game from Developer PowerShell, run `cl /std:c++17 /EHsc Console.cpp /Fe:findcrime-console.exe` from the source directory.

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

[Return to the opening](#start-the-investigation)
