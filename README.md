![VESTIGE — The Midnight Breach. A transfer of 842 MB from PC-04 to VX-8821.](docs/case/title.svg)

# VESTIGE

**02:34 AM. A confidential archive just left Nexora’s finance office.** The computer says Ali Khan did it. You have one shift to find out whether the computer is telling the whole story.

[**Play the case ↓**](#choose-your-first-lead)　 ·　 [Download Windows x64](https://github.com/Badarulnisa/Vestige/raw/refs/heads/main/demo/VESTIGE-Windows-x64.zip)　 ·　 [USB Vault](#usb-vault)　 ·　 [C++ design](#inside-the-project)　 ·　 [Build](#build-and-test)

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

## Run the demo

1. Download the [demo ZIP](demo/VESTIGE-Windows-x64.zip). If GitHub shows the file page, choose **Download raw file**.
2. Extract the ZIP and open **VESTIGE.exe** on Windows 10 or 11 x64.
3. Start fresh from **Overview**, or choose **Load case → Rehearsal.vcase** for a presentation with all records collected and the verdict still open.

The app runs offline. You only need a USB drive for the optional vault. The included executable is an unsigned student build. Review the source or build locally if you prefer. The case logic has automated tests. Windows GUI and physical USB behavior still need hands-on verification.

<details>
<summary><strong>Verify the downloaded ZIP in PowerShell</strong></summary>

Open PowerShell in the download folder and run the following command.

```powershell
Get-FileHash .\VESTIGE-Windows-x64.zip -Algorithm SHA256
```

Expected SHA-256 for the packaged demo

```text
ee6a26f6f143f0e1ea0ad2c46eeba191e596516b24a08c21d5f867adbb0cf677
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
.\build\Release\VESTIGE.exe
```

[CMakeLists.txt](CMakeLists.txt) separates the GUI executable from the test program. Compiling every CPP file into one program would combine two entry points.

</details>

<details>
<summary><strong>Portable case tests on Linux or macOS</strong></summary>

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

[Tests.cpp](Tests.cpp) checks journal matching, node pairs, evidence rules, contradictions, verdicts, rank progression, chronology, reports and save validation. The Windows interface, hashing and USB notifications require separate testing.

</details>

## Project notes

Developed as a C++ OOP lab project by [Badarulnisa](https://github.com/Badarulnisa). The case, employees and company are fictional.

The Windows USB module adapts the workflow of [Muhammad Mubeen’s USB Hardware Lock](https://github.com/Muhammad-Mubeen045/USB-HARDWARE-LOCK). The [original MIT notice](LICENSE) is included.

[Return to the top](#vestige)
