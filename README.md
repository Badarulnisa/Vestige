![VESTIGE • Case 001 • The Midnight Breach • Floor plan of the finance office](docs/scene.svg)

# VESTIGE

**Who was sitting at PC-04 when 842 MB of confidential data left the company?**

At 02:34, a transfer finished under Ali Khan’s account. Five employees had access to the building. Your job is to establish who used the workstation, which USB drive received the archive, and whether the evidence supports an accusation.

VESTIGE is a native **C++17 desktop application for Windows x64**. It combines a fictional investigation with local tools for inspecting files, comparing hashes, recording research and protecting exported reports.

**[Download the Windows demo](https://github.com/Badarulnisa/VESTIGE/raw/refs/heads/main/demo/VESTIGE-Windows-x64.zip)** · [Try the case here](#try-the-case-here) · [USB Vault](#usb-vault) · [Explore the C++](#inside-the-project) · [Build and test](#build-and-test)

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

## Try the case here

Open the evidence drawers in any order. Decide what each record proves before reading the next one. This short exercise works inside the README. The Windows app tracks your choices, links and verdict.

<details>
<summary><strong>01 · Workstation</strong> — Whose account was active?</summary>

**02:10 · PC-04** — A local session resumed under `ALI.K`. At 02:21 the acquisition archive was opened.

The log establishes the account and computer. Can you place the account owner at the keyboard?

</details>

<details>
<summary><strong>02 · Removable media</strong> — Where did the archive go?</summary>

**02:15 · PC-04** — A removable drive appeared as `E:` with serial `VX-8821`.

**02:34 · File audit** — The transfer of 842 MB to `VX-8821` completed. Look for that serial in the cabinet before deciding who held the drive.

</details>

<details>
<summary><strong>03 · Cameras</strong> — Who was in the room? Contains a major clue.</summary>

**23:58 · Previous evening** — Ali left through the lobby.

**01:52 · East corridor** — Sara Malik entered the finance office.

**02:33 · Finance office** — Frame 2771 shows Sara at PC-04 with the transfer dialog open. Compare the time with the completion event.

</details>

<details>
<summary><strong>04 · East door</strong> — Does a badge identify its holder?</summary>

**01:45 · Access control** — Badge `S-02`, assigned to Sara Malik, opened the door. A badge can be borrowed. The corridor observation provides a separate check.

</details>

<details>
<summary><strong>05 · Cabinet</strong> — Who signed for the drive?</summary>

**18:30 · Previous evening** — Sara Malik signed out `VX-8821`. The register shows no return before the incident. A staff message also suggests a possible motive. Which of those two records links her directly to the device?

</details>

<details>
<summary><strong>Interview challenge</strong> — Spot the contradiction</summary>

Sara says she left at nine and never came back. Open **Interviews → Sara Malik → Begin interview**, then collect the east corridor record from camera marker **03**. The overview flags the contradiction regardless of which action you performed first.

</details>

<details>
<summary><strong>Reveal the verdict and the three required exhibits</strong></summary>

Select **Sara Malik** under **Submit verdict** and cite these records.

| Exhibit | Establishes |
|---|---|
| EV-11 · Office workstation | Sara was at PC-04 while the transfer dialog was open. |
| EV-08 · Equipment register | The destination drive was issued to Sara. |
| EV-05 · Transfer completed | The archive reached that drive. |

The case uses a fixed rule for these three exhibits and the selected suspect. Extra citations are allowed. A correct verdict earns **Detective**. Collect all 12 exhibits and interview all five suspects for **Lead investigator**.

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
