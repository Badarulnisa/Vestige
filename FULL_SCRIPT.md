# The Black Ledger · Complete playable script

**Spoilers throughout.** This is the writer and examiner copy. Use PLAY.txt for a first playthrough.

Direct Zain Mirza through a single investigation in Lahore. Ayesha Noor works by phone. Each numbered entry is an inspectable prop. Witnesses 7 and 8 respond after the indicated record is shown. File the listed finding after solving the puzzle and challenging a witness. Chapter 2 requires Sara. Decisions change the next scene. The shared investigation then continues to the same next question. The final panel evaluates the entire path.

# Act I · The Midnight Breach

## 1 · 03:17 AM

Rain has washed the chalk off the parking bays. Upstairs, a printer spits out the same page again and again. Zain Mirza pulls it free. It is a dismissal notice for Ali Khan. The signature line is still warm.

Ayesha calls. 'They wrote the incident report before anyone checked the machine. Find out what happened before HR gets here.'

**Objective** Establish how the archive left PC-04. Pair the session record with the transfer receipt.

1. **PC-04 / session** 02:10  ALI.K resumed locally. No password challenge. The previous session began at 18:40.
2. **Lobby / frame 810** 23:58  Ali leaves carrying a blue folder. This camera cannot see the east door.
3. **Device log** 02:15  Removable drive VX-8821 attached as E: on PC-04. No second attachment on this station.
4. **Copy receipt** 02:34  PC-04 completed a local copy of ACQUISITION.ZIP to VX-8821. 842 MB written.
5. **Printer queue** 03:02  Pending disciplinary action. Author: Director's office. Basis: account name. The first guard report was logged at 03:09.
6. **Desk photograph** An empty coffee cup hides a yellow adhesive label. On the underside Zain reads '47 / DO NOT RETIRE'. He photographs it.

**7 · Ali** I logged out. I always do.

Show 1 → Ali rubs the blue folder. 'The printer froze. I left the session open. I thought I would be gone a minute.'

**8 · Bilal** I wrote the first report. Management heard from me.

Show 5 → 'Then how did they print that before I called?' Bilal looks up at the dome camera.

**Puzzle** How many whole minutes passed between drive attachment and copy completion? `P 19` 02:34 minus 02:15 gives a 19-minute window.

- Find the USB device log and copy receipt.
- Look at records 3 and 4. Then challenge Ali with record 1.
- 19 minutes. Cite 1 and 4 for the open session and completed copy.

**Ayesha** I checked the print service. It runs independently of Ali's login. His account could stay open without printing anything.

1. Ali must have entered his password
1. Someone used an existing session for a local USB copy
1. The file was sent by email

`F 2 1 4` Zain circles the word 'someone'. The guard returns with a still. A woman sits in Ali's chair. A phone glows against her cheek.

Kamran wants the machine back. Which record should Zain preserve first?

1. Preserve the original camera reel
2. Secure a signed copy of the premature dismissal notice

## 2 · The woman in the footage

**Previous D 1** Zain finds Sara Malik watching rain collect in a crack in the interview-room glass. 'Do you know how long a company keeps someone on payroll after they leave?' she asks.

The original reel shows her waiting for a call. The recorder runs behind the office clock.

**Previous D 2** Zain finds Sara Malik watching rain collect in a crack in the interview-room glass. 'Do you know how long a company keeps someone on payroll after they leave?' she asks.

The signed notice is safe. Ayesha salvaged two frames before the recorder rotated. The recorder runs behind the office clock.

**Objective** Identify the operator. Pair the desk frame with the transfer event. Get Sara's response.

1. **Camera calibration** At 03:00 master time CAM-04 displayed 02:56. The offset was constant. CAM-03 uses master time.
2. **CAM-04 / frame 2771** 02:29 camera time. Sara Malik alone at PC-04, hand on mouse. Copy dialog shows VX-8821. The office mirror shows no one else.
3. **East entrance** 01:45 master. Sara's badge opened the door. 01:52 master. CAM-03 shows Sara entering finance alone.
4. **Device register** 18:30 previous evening. Sara signed out VX-8821. The next line on the scan is cropped.
5. **Transfer event** 02:34 master. The same copy shown in frame 2771 completes from PC-04 to VX-8821.
6. **Preserved evidence** **Previous D 1** Original audio: 'He said he would call me when the light went out.' Sara looks towards the recorder.

**Previous D 2** Signed notice: the office requested immediate reassignment of the employee number after dismissal.

**7 · Sara** I left at nine. I never went back.

Show 2 → 'Stop there. That is my brother's number on the screen. If I tell you what I did, will you find Danish?'

**8 · Hamza** The picture is five minutes too early.

Show 1 → 'Four minutes slow. So the camera saw the copy one minute before it completed. I was reading raw time.'

**Puzzle** What master time corresponds to frame 2771? Use HH:MM. `P 02:33` Add four minutes to the camera reading. The transfer was still running.

- Compare the clocks before reading the desk frame.
- The desk camera is slow. Add four minutes. Present frame 2771 to Sara.
- 02:33. Cite 2 and 5. A camera proves presence, not motive.

**Ayesha** I recovered the calibration sheet. Use master time for your conclusion. The camera timestamp itself stays unchanged.

1. Sara operated the copying workstation
1. Ali operated it because his name appears
1. Sara planned the entire breach

`F 1 2 5` Sara lets go of the phone. 'They told me to take the files out, or my brother would pay for what they found in payroll.'

Zain can promise discretion or put her statement on the official channel.

1. Keep the promise and contact Sara privately
2. Record her name on the shared incident channel

## 3 · The message

**Previous D 1** A phone vibrates inside the evidence bag. Zain reads the contact name twice. Danish Malik. Sara gives him the original conversation. 'You kept your word.'

The last draft claims the files were already on the drive two minutes before the copy finished. Was there another transfer?

**Previous D 2** A phone vibrates inside the evidence bag. Zain reads the contact name twice. Danish Malik. Sara saw her name in the incident bulletin. She refuses another call. Ayesha retrieves the recipient's archived copy.

The last draft claims the files were already on the drive two minutes before the copy finished. Was there another transfer?

**Objective** Determine why the draft was early. Pair the printed instruction with the revision history.

1. **Message M19** 01:38  Display name: Danish. 'Take the drive. Delete the records. Or your brother answers for payroll.' The message came through a company relay.
2. **Three saved drafts** 01:57 I cannot do this.
02:18 I have access.
02:32 The files are on the drive. I will bring it tomorrow.
Last edit: paste from template 61. No delivery receipt.
3. **Receipt attachment** receipt.jpg / first bytes 50 4B 03 04. Indexing is paused pending type identification.
4. **Signature guide** JPEG begins FF D8 FF. PDF begins 25 50 44 46. ZIP begins 50 4B 03 04.
5. **Order 61 / carbon copy** 01:19  Printed instruction: paste this reply while copying. 'The files are on the drive. I will bring it tomorrow.' The author field was torn off.
6. **Personal thread** **Previous D 1** Sara: 'Danish called me Little Kite. He never used my name.' A photo shows his badge NX-0047.

**Previous D 2** The archive omits family photographs. A payroll reference remains: NX-0047.

**7 · Zoya** That draft is proof somebody finished earlier.

Show 2 → 'A paste? Then I was wrong. The carbon paper tray might still have the instruction underneath.'

**8 · Bilal** If the phone says Danish, it must be Danish.

Show 1 → 'We use that relay for switchboard shifts. The name stays the same when the duty officer changes.'

**Puzzle** Which container matches receipt.jpg? Enter JPEG, PDF or ZIP. `P ZIP` The ZIP header contradicts the extension. Inside, the index lists NX-0047 and a recorder backup.

- Read the two attachment records side by side.
- Match the first four bytes. Then compare the carbon copy with the pasted text.
- ZIP. Cite 2 and 5. Timing a paste does not time a completed transfer.

**Ayesha** The drafts never left the machine. Look for what someone wanted Sara to say, and when those words first existed.

1. Danish personally wrote the threat
1. A second successful copy is proven
1. A prewritten reply was pasted before completion

`F 3 2 5` Ayesha reads the personnel record aloud. 'Danish Malik. Status: deceased. Eight months ago.' Sara's last message arrives: 'Who was I talking to?'

Only one request can reach the night clerk before shift change.

1. Preserve the relay routing history
2. Request the original personnel amendment

## 4 · The impossible login

**Previous D 1** Zain pins a badge photograph beside the personnel record. Both say NX-0047. The number has just lit up on the live session monitor. Ayesha sends the preserved route. It ends at the company's own reception desk.

Kamran wants a name before he goes upstairs. 'Give me something I can say on camera.'

**Previous D 2** Zain pins a badge photograph beside the personnel record. Both say NX-0047. The number has just lit up on the live session monitor. Ayesha sends a personnel amendment. The signature belongs to a departmental stamp.

Kamran wants a name before he goes upstairs. 'Give me something I can say on camera.'

**Objective** State what the login proves. Cite the personnel entry and the verified authentication event.

1. **Personnel file** NX-0047 / Danish Malik. Company status changed to deceased eight months ago. Civil confirmation field blank.
2. **Activity export** A forwarded spreadsheet says '02:37 Danish in office'. No device or source column. File digest ends 77AC.
3. **Signed server record** 02:37 master / successful authentication NX-0047. Session issued through shared terminal R7. No individual verification. Digest ends 9B42.
4. **Archive verification** Trusted fingerprint suffix 9B42. Copy A ends 77AC. Copy B ends 9B42. Shortened values are for this classroom puzzle only.
5. **Night clerk** **Previous D 1** R7 sent M19 under a shared desk identity. Three people had access. Next lead: the duty roster.

**Previous D 2** The death flag was entered in bulk with sixteen other records. Next lead: the original roster.
6. **Recorder index** The second line lists BK-0904. It is a backup drive for the recorder, not a second attachment on PC-04. Destination: Meridian House.

**7 · Kamran** The spreadsheet puts Danish inside the building.

Show 3 → 'So the machine recorded an account and no face. Keep that sentence in your report.'

**8 · Ayesha** My first instinct was to call the family.

Show 1 → 'An internal flag with no civil confirmation. I will check who filed it before I make that call.'

**Puzzle** Which copy matches the trusted fingerprint suffix? Enter A or B. `P B` Only B matches this exercise's reference. A matching record still cannot identify a person.

- Read the archived fingerprint before trusting a forwarded file.
- Compare the final four characters, then ask who could use R7.
- B. Cite 1 and 3. The account was active. The operator is unknown.

**Ayesha** The system checked credentials. It has no way to recognize Danish's face. Check the supplied fingerprint before you trust the export.

1. Danish has been proved alive
1. NX-0047 authenticated after the recorded death. Operator unknown
1. Sara used the account

`F 2 1 3` Zain writes two lines. One records the login. The other leaves the operator blank. For the first time all night, Kamran has nothing to add.

Where should the unredacted lead go?

1. Keep it with Ayesha under restricted review
2. Send the lead to the shared investigation team


**Optional dialogue** In chapter 3, challenging Bilal after challenging him in chapter 1 adds “You caught the time difference once already. Ask who gets advance copies.” In chapter 4, challenging Ayesha after finding the desk photograph adds “47 / DO NOT RETIRE. Someone knew the number was still in use.”

**Act I handoff** The shared desk forwards the lead if chapter 4 used D 2. Otherwise Sara cuts contact if chapter 2 used D 2. With D 1 throughout and record 6 in chapters 1 and 4, Sara recognizes the recorder label. Otherwise she agrees to meet Zain at first light.

# Act II · The Puppeteer

## 5 · The Dead Man's Phone

"You found my account. Now find out who declared me dead." The call ends before Zain can ask the caller his name. At the exchange, a repairman is winding red thread around a cracked receiver. Sara says Danish did that to all his things. The repairman says half the city does it.

**Objective** Which channel carried M19?

1. **Call receipt** The incoming call used a public extension. No speaker verification.
2. **Carrier slip** Danish's SIM was retired on 12 April. Service never resumed.
3. **Contact cache** The display label DANISH is stored on Sara's phone against several endpoints.
4. **Relay ledger** M19 originated on company desk R7. The relay copied the contact label into the message.
5. **Relay clock** The clock reads 01:44 for M19. It runs six minutes fast.
6. **Repair ticket** Red thread supplied in bulk to the entire exchange.

**7 · Sara** I knew it was him when I saw the name.

Show 3 → I saved the help desk under his name so I could reach him on shift. I forgot about that.

**8 · Operator** It came from his SIM.

Show 2 → I was reading the subscriber field. The number was retired. Check our company gateway.

**Puzzle** What was the master time for M19 in HH:MM? `P 01:38` Subtract six minutes from the relay reading.

**Ayesha and hints**

- I checked the carrier history. The old name survived longer than the service.
- Compare records 2 and 4. Challenge Sara with record 3.
- Puzzle answer 01:38. File F 2 2 4.

**Findings**

1. Danish's active SIM
1. The company relay
1. A verified personal call

`F 2 2 4` Zain writes R7 on the repair ticket. Underneath, he finds the pressure marks of a duty swap.

Who should hear the recording first?

1. Play it privately for Sara → Sara remembers a squeaking chair behind the caller.
2. Send a transcript to the shift office → The office recognizes the relay's two-note chime.

## 6 · A Borrowed Voice

The reception chair squeals when Zain sits down. A duty card still says Hamza. On the security monitor Bilal is taking a cup of tea from someone just outside the picture. Zain rewinds until the steam runs back into the cup.

**Objective** Distinguish the messenger from the author.

1. **Duty card** Hamza assigned to R7 until 02:00. Relief notes are on the reverse.
2. **Reception camera** 01:38 master. Bilal alone at R7 presses Send on a window marked M19.
3. **Lift ticket** Hamza made a recorded plant-room call from 01:35 to 01:43.
4. **Carbon copy** Order 61 contains the exact threat and a scripted reply. Printed at 01:19, before the relief shift began.
5. **Desk audit** M19 sent locally at 01:38. No remote session.
6. **Tea receipt** Two cups delivered by Naila. The second was paid for by the director's office.

**7 · Bilal** I didn't write those words.

Show 2 → I pressed send. Naila brought a sealed envelope and said it was a drill. I knew better.

**8 · Naila** The dispatch order came after the message.

Show 4 → I remember the envelope now. The printer had already folded it shut.

**Puzzle** How many minutes separated printing and sending? `P 19` 01:38 minus 01:19 is nineteen minutes.

**Ayesha and hints**

- The hand on the keyboard and the voice giving orders can belong to different people.
- Compare records 2 and 4. Challenge Bilal with record 2.
- Puzzle answer 19. File F 3 2 4.

**Findings**

1. Hamza sent it
1. Bilal invented the wording
1. Bilal sent prepared wording

`F 3 2 4` Bilal pulls the duty card from its sleeve. On the back a courier has drawn two rectangles. Only one has a tick.

How should Zain record Bilal's cooperation?

1. Use a protected witness code → Bilal volunteers the courier's locker number.
2. Use his name in the dispatch inquiry → Naila releases a duplicate dispatch manifest.

## 7 · The Second USB

A baggage carousel turns in the basement of Meridian House. There is no luggage on it. A grey tray makes the same journey every thirty seconds. On its third pass Zain notices a strip of tape precisely the width of a thumb drive.

**Objective** Identify the second parcel by custody and reference.

1. **Tray label** Parcel 61-B. Recorder room. The courier signed for it at 02:36.
2. **Client receipt** VX-8821 received 842 MB on PC-04 at 02:34.
3. **Full register** Parcel 61-B contains BK-0904. The other line assigns VX-8821 to Sara.
4. **Intake table** A = VX-8821 / 71B0. B = BK-0904 / 4AF9. Classroom digest suffixes only.
5. **Recorder reference** The independent recorder's signed digest ends 4AF9. The matching intake item is B.
6. **Dispatch note** The handover point is chair 17 in the employee waiting room.

**7 · Courier** Both packages came from finance.

Show 1 → The second was already sealed when I got to the recorder room.

**8 · Hamza** The cropped register only showed one device.

Show 3 → The missing line is our independent recorder backup. It runs even when the desktop is off.

**Puzzle** Which intake item matches the signed reference, A or B? `P B` The supplied reference and item B both end in 4AF9.

**Ayesha and hints**

- Match the parcel number first. Then compare the supplied fingerprints.
- Compare records 3 and 5. Challenge Courier with record 1.
- Puzzle answer B. File F 1 3 5.

**Findings**

1. BK-0904 carried the recorder backup
1. Both drives came from PC-04
1. VX-8821 held the backup

`F 1 3 5` Ayesha finds a voice memo indexed to chair 17. The woman on it says, "They only pay me when I don't come to work."

How will the recorder travel?

1. Seal the original and examine a copy → An independent seal preserves the recorder's history.
2. Borrow the unsealed original for a quick review → The courier refuses to certify the gap in custody.

## 8 · Empty Chair

Chair 17 has a cardigan draped over its back. A paper cup beside it is still warm. The receptionist says the woman left in an ambulance. There is no ambulance on the street camera. Zain finds a child's drawing under the cup.

**Objective** What is the last supported destination?

1. **Visitor book** Visitor M-17 arrived at 05:10. A receptionist added 'hospital' later in blue ink.
2. **Exit camera** 05:26. A woman matching the visitor walks unassisted into the staff lift.
3. **Lift history** 05:26 staff lift goes directly from reception to payroll floor 6. No other stop.
4. **Street camera** No ambulance entered the forecourt. The rear door is outside the frame.
5. **Drawing** Seventeen little windows and a kite. Initials M.A. on the reverse.
6. **Clinic desk** No admission under the visitor's name. Unregistered patients remain possible.

**7 · Receptionist** She couldn't walk.

Show 2 → She asked me to say that. She was afraid of the man waiting by the front door.

**8 · Porter** The lift stopped in the car park.

Show 3 → I was looking at yesterday's maintenance screen.

**Puzzle** How many minutes passed between arrival and the lift trip? `P 16` The visitor book reads 05:10 and the camera reads 05:26.

**Ayesha and hints**

- The lift log covers the whole trip. The street camera covers only one entrance.
- Compare records 2 and 3. Challenge Receptionist with record 2.
- Puzzle answer 16. File F 2 2 3.

**Findings**

1. Hospital
1. Payroll floor
1. An unknown ambulance

`F 2 2 3` In the lift mirror someone has written 0047 in soap. The doors open on a floor of empty desks. Every attendance light is green.

Who searches payroll with Zain?

1. Invite Ayesha to examine the originals → Ayesha recognizes the old payroll template.
2. Request a supervisor's inventory → A supervisor supplies an inventory signed at dawn.

# Act III · The Missing Names

## 9 · Employee 47

The payroll clerk brings Danish's personnel jacket in a kitchen freezer bag. A pipe burst last winter, she says. The certificate at the front is perfectly dry. The sheet behind it has a tide mark through the date.

**Objective** What continued after the status change?

1. **Personnel jacket** An internal amendment marks NX-0047 deceased. No certificate number.
2. **Batch log** Job B17 replaced seventeen active statuses with deceased at 23:10.
3. **Civil reply** No matching registration found in the supplied district search. Other districts were not checked.
4. **Payroll run** NX-0047 remained payable after B17. Twelve transfers cleared.
5. **Approval slip** The department stamp was applied to an entire stack at once.
6. **Margin note** Mariam Ali, visitor M-17, wrote 'Ask where the change goes' beside the first transfer.

**7 · Clerk** We stopped payment as soon as the flag changed.

Show 4 → Those were supposed to be reversals. They cleared as wages.

**8 · Kamran** One typo is all we have.

Show 2 → Seventeen? Send me the list before you show anyone else.

**Puzzle** How many accounts besides Danish's changed in B17? `P 16` One of the seventeen is NX-0047.

**Ayesha and hints**

- The civil search was limited. The pay history is stronger evidence of a process failure.
- Compare records 1 and 4. Challenge Clerk with record 4.
- Puzzle answer 16. File F 1 1 4.

**Findings**

1. Payments to a flagged employee record
1. Verified death benefits
1. Attendance in person

`F 1 1 4` Zoya gives Zain three slips she has kept in her purse. She has carried them for eight months.

Which trail should be copied first?

1. Copy the batch history → The batch history reveals a nightly sweep.
2. Copy the payment approvals → The approvals show the same counterparty code.

## 10 · Ghost Payroll

Zoya places three bus tickets on the desk. "Pretend these are bank accounts." She moves coins between them until every ticket is empty. Then she opens her other hand. All the coins are there.

**Objective** Where did the sampled wages end up?

1. **Payment extract** Three sample accounts receive 4000, 3500 and 2500 rupees.
2. **Sweep log** At midnight all three balances move to settlement ID S14. No employee withdrawal.
3. **Expense memo** A proposed bank fee of 100 rupees was rejected before processing.
4. **Settlement directory** S14 belongs to Kite Facilities, a supplier. It is not an employee account.
5. **Personal account** No individual beneficiary is listed in this settlement extract.
6. **Snapshot index** Two copies of the payroll ledger were stored under the label Archivist.

**7 · Zoya** We were supposed to pay individuals.

Show 2 → At midnight their pay went to a supplier. I started keeping snapshots.

**8 · Accountant** The difference is a service fee.

Show 3 → Then somebody used a rejected proposal as cover.

**Puzzle** How many rupees reached S14 from the three samples? Use digits. `P 10000` All three payments were swept. The rejected fee did not apply.

**Ayesha and hints**

- Separate the account owner from the person who ultimately controls it.
- Compare records 2 and 4. Challenge Zoya with record 2.
- Puzzle answer 10000. File F 3 2 4.

**Findings**

1. With the clerk personally
1. In three cash withdrawals
1. In a supplier settlement account

`F 3 2 4` Every supplier address points to a different office. The postman laughs when he sees the list. "They all fit in the same letterbox."

How should the address check proceed?

1. Use the public tenancy register → The register lists one collection box.
2. Meet the caretaker in person → The caretaker hands over a common mail key receipt.

## 11 · Seventeen Empty Offices

The brass plates at Meridian House run from 101 through 117. Behind each door there is only a shallow cupboard. The caretaker has been paid for years to dust the plates every Tuesday.

**Objective** What can the address evidence establish?

1. **Tenancy register** Units 101 through 117 inclusive are correspondence addresses with no occupied rooms.
2. **Electricity record** The entire corridor shares one lighting circuit.
3. **Collection sheet** All seventeen unit numbers use box K14, collected under one authorization.
4. **Business cards** Seventeen different trading names. Three use an identical fax number.
5. **Authority letter** Kite Facilities acts as mail agent. Agency alone does not establish ownership.
6. **Lost property** An old team photograph was tucked into the K14 envelope.

**7 · Caretaker** There are seventeen full offices upstairs.

Show 1 → They pay for addresses. The desks in the brochure were rented for a day.

**8 · Postman** Different people pick up each letter.

Show 3 → Separate envelopes, yes. I put them all in the same locked box.

**Puzzle** How many numbered units are in the inclusive range? `P 17` 117 minus 101 plus one includes both endpoints.

**Ayesha and hints**

- Common mail handling is a lead. Ownership requires separate evidence.
- Compare records 1 and 3. Challenge Caretaker with record 1.
- Puzzle answer 17. File F 2 1 3.

**Findings**

1. All tenants are criminals
1. The addresses share a collection point
1. The same person owns every firm

`F 2 1 3` In the photograph Danish stands beside a woman with her face cut away. A reflection in the window still shows her badge.

Where should Zain take the photograph?

1. Scan it under witness supervision → The witnessed scan retains the window reflection.
2. Ask the photographer for a duplicate → The photographer sends the original contact sheet.

## 12 · The Photograph

Ayesha holds the print against the light. "Look at the window, not the hole." A badge hangs backwards in the reflection. Zain recognizes the habit of wearing it inside out. Zoya did that whenever she crossed the factory floor.

**Objective** Who shared the deposit with Danish?

1. **Photo inventory** The print is dated before Danish disappeared. Its date cannot establish later survival.
2. **Window enlargement** Reflected badge digits read 620. The image is horizontally mirrored.
3. **Staff register** Badge 026 was assigned to Zoya. Badge 620 belonged to a contractor.
4. **Archive receipt** Danish and the holder of badge 026 jointly deposited payroll snapshots in box K14.
5. **Press clipping** The factory opened two years before the employment amendment.
6. **Contact sheet** A chalkboard behind the team reads 'Two copies. Two hands.'

**7 · Zoya** I hardly knew Danish.

Show 4 → We took turns keeping the ledger. He worried that a single copy could be changed.

**8 · Ayesha** I thought the badge belonged to a contractor.

Show 2 → I forgot the window reversed it. Check the leading zero.

**Puzzle** Read the badge in its original direction. Keep all three digits. `P 026` The mirror reverses 620 to 026.

**Ayesha and hints**

- Resolve the badge against the directory before trusting a familiar face.
- Compare records 3 and 4. Challenge Zoya with record 4.
- Puzzle answer 026. File F 1 3 4.

**Findings**

1. Zoya
1. The contractor
1. The photographer

`F 1 3 4` Zoya asks to see the last page of Zain's old report. "You signed for our envelope. Why is the page count different now?"

Where should Zain keep the scan?

1. Give a sealed duplicate to Zoya → Zoya agrees to compare her duplicate later.
2. Keep the only working copy in the bureau → The bureau logs a single copy in its own cabinet.

# Act IV · The Investigator

## 13 · Someone Is Watching

Zain's desk phone rings. A man's voice reads the last sentence of a note Zain has just typed. Across the room the blinds are closed. Ayesha turns his monitor towards the wall. The caller keeps reading.

**Objective** Where could someone have read the note remotely?

1. **Phone log** Extension 12 received a call at 10:18. Caller ID withheld.
2. **Print queue** 10:14. A live transcript of desk 12 went to review channel Q8. The line about the envelope is present.
3. **Window camera** The blinds remained closed from 10:00 until noon.
4. **Channel directory** Q8 is the internal review room. Its printer serves multiple supervisors.
5. **Service order** Automatic review copies were enabled at 09:57. The order bears a departmental stamp.
6. **Wastebasket** A torn receipt reads 'K14 / three pages'. The case file contains two.

**7 · Technician** Nobody printed your note.

Show 2 → I only checked the local tray. A copy went upstairs.

**8 · Kamran** That room is mine alone.

Show 4 → Three deputies have keys. I wanted you to stop asking them questions.

**Puzzle** How many minutes before the call did the transcript enter the queue? `P 4` The queue received the note at 10:14 and the call came at 10:18.

**Ayesha and hints**

- Trace the output channel before naming the caller.
- Compare records 2 and 4. Challenge Technician with record 2.
- Puzzle answer 4. File F 2 2 4.

**Findings**

1. The street
1. The review room
1. Only on Zain's monitor

`F 2 2 4` In the warm tray upstairs lies a page headed K14. The first line is in Zain's handwriting. The last line is missing.

Who should verify the page count?

1. Ask the archive registrar → The registrar breaks a wax seal in front of two witnesses.
2. Ask Zoya to check the deposit stub → Zoya finds the faint third impression on her carbon receipt.

## 14 · Altered Evidence

The archive smells of damp cardboard. On the wall a notice warns against removing staples. Zain counts two holes in the first page and four in the second. Ayesha puts a ruler between them. "Somebody bound this twice."

**Objective** What defect is documented in file C?

1. **Deposit stub** K14 original, three pages. Witness annex included. Classroom fingerprint 8E21.
2. **Cabinet copy** K14 file C, two pages. No annex. Fingerprint 020A.
3. **Fax record** A two-page summary was routinely faxed. It was marked SUMMARY.
4. **Audit ledger** File C was relabelled ORIGINAL at 16:40, after checkout. Its index still promises three pages.
5. **Recovery set** Set A, three pages, 8E21. Set B, two pages, 020A. Short fingerprints are puzzle values.
6. **Staples** The staple holes are consistent with rebinding. They cannot establish who moved a page.

**7 · Archivist clerk** It is just the fax.

Show 4 → A fax should never occupy the original slot.

**8 · Ayesha** I remember signing two sheets.

Show 1 → I signed the cover and a promise to keep the annex separate. Someone joined those facts.

**Puzzle** Which recovery set matches the intake fingerprint and length, A or B? `P A` Only A has three pages and the reference value 8E21.

**Ayesha and hints**

- Separate a legitimate summary from a change in its classification.
- Compare records 1 and 4. Challenge Archivist clerk with record 4.
- Puzzle answer A. File F 1 1 4.

**Findings**

1. A substitute is indexed as the original
1. A fax never existed
1. Zain personally removed a page

`F 1 1 4` On the reverse of the third page a pencil mark has survived. Z.M. Ayesha takes a step away from the table.

How will Zain handle the recovery set?

1. Request independent resealing and a custody review → A registrar certifies the recovery and records any earlier custody gaps.
2. Take the loose pages home without a receipt → The registrar will only certify what was on the table before Zain left.

## 15 · Zain's Signature

Eight months earlier Zain had been trying to get home before his father's last bus. He remembers the engine running outside. He does not remember the words above his signature. Now he reads them out loud.

**Objective** What did Zain actually sign for and later overlook?

1. **Gate ledger** Zain left at 16:09. No return was recorded that afternoon.
2. **Signed intake** 16:05. Zain acknowledged receipt of a sealed K14 envelope. Contents unchecked.
3. **Review stamp** 16:40. Supervisor accepted a two-page original under Kamran's review number.
4. **Old report** Zain later wrote 'annex absent, routine'. He never requested the underlying witness order.
5. **Bus ticket** A ticket was bought at 16:12. The passenger is unnamed.
6. **Ink analysis** Signature consistent with Zain's specimen. No indication of a copied signature.

**7 · Zain** I must have certified every page.

Show 2 → I certified a seal. Later I wrote a conclusion I had no grounds to write.

**8 · Kamran** You were standing beside me at review.

Show 1 → I remember your coat on a chair. Perhaps that is what I saw.

**Puzzle** How many minutes separate the signed intake and supervisor review? `P 35` 16:40 minus 16:05 is 35 minutes.

**Ayesha and hints**

- Compare the promise signed at intake with what the later report claimed.
- Compare records 2 and 4. Challenge Zain with record 2.
- Puzzle answer 35. File F 3 2 4.

**Findings**

1. He approved the payroll batch
1. He certified a death
1. He received a seal and dismissed a missing annex

`F 3 2 4` Zain writes a correction in his own name. There is one line left to fill in. Who had asked to move the witness?

Where should the correction go?

1. Attach it to the independent inquiry → The inquiry opens a separate review of Zain's earlier work.
2. Give a copy to Kamran for comment first → Kamran returns the correction folded around a witness order.

## 16 · The Betrayal

Ayesha waits in the stairwell with her shoes in her hand. "I took him out the back. It was the only door without a camera." Upstairs, Kamran calls a press conference and asks for a photograph of Sara.

**Objective** Which actions explain the missing statement and false label?

1. **Witness order** Ayesha moved Danish to protected accommodation at 16:20. The signed order requires a sealed annex.
2. **Press brief** Kamran requested a single suspect before reviewing the transfer logs.
3. **Annex receipt** Independent clerk received the sealed witness statement at 16:24 under protective order.
4. **Review audio** Kamran says 'Call the short copy the original. The missing page brings our last inquiry back.'
5. **Payroll access** No payment approval appears under the witness order.
6. **Transfer ticket** The van took one passenger to a protected address. Destination redacted.

**7 · Ayesha** I told you everything.

Show 1 → I signed the incomplete summary so nobody could trace him. I should have told you about the seal.

**8 · Kamran** I was protecting a witness.

Show 4 → I was protecting the last inquiry. Yours as much as mine.

**Puzzle** How many minutes after the move was the annex logged? `P 4` The move is logged at 16:20 and receipt at 16:24.

**Ayesha and hints**

- Compare the order with Kamran's own words. Their reasons were different.
- Compare records 1 and 4. Challenge Ayesha with record 1.
- Puzzle answer 4. File F 2 1 4.

**Findings**

1. Ayesha ordered the wage sweep
1. Ayesha protected a witness and Kamran concealed the omission
1. Kamran authored M19

`F 2 1 4` Kamran turns off the microphone. Through the stairwell door a reporter asks whether Sara has confessed. Ayesha holds out a phone with one number on it.

How should Zain approach the witness?

1. Use the protected line and redact the address → Ayesha waits beside Zain until the protected line connects.
2. Send the unredacted order to the shared desk → The witness moves again. An independent officer offers a screened interview.

# Act V · The Black Ledger

## 17 · The Hidden Witness

A man in a laundrette folds a shirt three times on a video feed. He holds a newspaper up to the lens. Zain asks him to stop. "Anyone can hold a paper. Tell me what you saw at reception."

**Objective** What is now established?

1. **Identity check** An independent officer verified Danish Malik in person against civil records this morning.
2. **Terminal log** 02:37. NX-0047 opened a session on R7. No biometric or individual check.
3. **Laundrette receipt** The receipt records a machine number and no customer name.
4. **Interview** Danish saw a finance runner leave envelope 61 with dispatch at 01:23, as he watched the reception feed. He left the building before midnight.
5. **Clerk statement** Three employees could use R7 during the authentication window.
6. **Family card** A kite drawn on a birthday card. Inside, 'Little Kite, I am sorry I let you think it.'

**7 · Danish** The login proves it was me.

Show 2 → I wanted Sara to know I was alive. I cannot tell her who used that desk.

**8 · Officer** We identified him from the newspaper.

Show 1 → That was for the video. I checked his identity before the call.

**Puzzle** How many people had access to R7 in the stated window? `P 3` The clerk lists three possible users. That does not select one.

**Ayesha and hints**

- Use the independent identity check for survival. Use the terminal log for its limits.
- Compare records 1 and 2. Challenge Danish with record 2.
- Puzzle answer 3. File F 1 1 2.

**Findings**

1. Danish survived, but the R7 operator is unresolved
1. Danish sent the threat
1. Danish died eight months ago

`F 1 1 2` Danish asks Zain to play the end of the recorder backup. "You will hear a clock chime twice. Wait for the second one."

Which channel should the audio team isolate first?

1. The boardroom microphone → The boardroom track catches a chair scraping back.
2. The corridor intercom → The intercom catches a familiar two-note chime.

## 18 · The Final Recording

The first chime is followed by nine seconds of silence. Then someone says, "Have the girl copy it where the camera sees her." Zain reaches for pause. Ayesha catches his wrist. The second chime sounds.

**Objective** Whose instruction paired a visible copy with removal of the backup?

1. **Boardroom audio** 01:16. Speaker directs dispatch to send template 61 as Danish and remove the recorder while Sara copies.
2. **Seating plan** Faris Siddiqui chaired the meeting. Three other people were present.
3. **Clock sample** First chime at 01:16:10. Second chime at 01:16:29. Both are on the continuous master.
4. **Signed minutes** Faris individually acknowledges his instruction to send the threat under Danish's label and collect the backup. Independent secretary countersigned.
5. **Envelope scan** Template 61 printed at 01:19. Its folded edge matches Bilal's retained carbon.
6. **Intercom** The chime is shared by all boardrooms. It cannot identify a speaker.

**7 · Secretary** We only discussed a fire drill.

Show 4 → He called it a drill when I objected. I wrote the instruction down word for word.

**8 · Faris** You cannot identify me by a bell.

Show 1 → I know what comes next. Did the secretary give you the minutes?

**Puzzle** How many seconds separate the two chimes? `P 19` Both fall in the same minute, 29 minus 10.

**Ayesha and hints**

- A seat and a voice are weak evidence alone. Find the explicit acknowledgment.
- Compare records 1 and 4. Challenge Secretary with record 4.
- Puzzle answer 19. File F 3 1 4.

**Findings**

1. Bilal's
1. Sara's
1. Faris's

`F 3 1 4` The secretary slides over two postcards. Both are signed The Archivist. The handwriting changes halfway through a sentence.

Who should examine the cards?

1. Invite both depositors separately → Two witnesses describe a shared name without hearing each other.
2. Ask the archive to release its countersigns → The archive releases a pair of independently witnessed declarations.

## 19 · The Archivist

One card says "I count the names." The other says "I count the days." Laid together, their torn edges make a ledger line. Zain sees how easy it was to believe a single person had written everything.

**Objective** Who used the shared archive name?

1. **First declaration** Danish identifies his signed deposits as odd entries under the name Archivist. Clerk witnessed the declaration.
2. **Threat label** M19 displayed Danish. The boardroom order directed dispatch to borrow his name.
3. **Second declaration** Zoya identifies her signed deposits as even entries under Archivist. A different clerk witnessed the declaration.
4. **Deposit series** Entries 01 through 08 inclusive. Odd and even entries alternate without gaps.
5. **Runner receipt** Bilal accepted an envelope and relayed the text. No share of S14 appears in his records.
6. **Box K14** A handwritten index reads 'Names to Danish. Dates to Zoya. Give both halves to the workers.'

**7 · Zoya** I was only keeping spare copies.

Show 3 → Even days were mine. If he missed one, I was supposed to take the ledger outside.

**8 · Danish** I had to write everything myself.

Show 1 → Only the odd pages. I wanted to keep her out of your report.

**Puzzle** How many of entries 01 through 08 belong to Zoya? `P 4` 02, 04, 06 and 08 are even.

**Ayesha and hints**

- Separate the borrowed family name from the two people signing the ledger.
- Compare records 1 and 3. Challenge Zoya with record 3.
- Puzzle answer 4. File F 2 1 3.

**Findings**

1. Faris alone
1. Danish and Zoya
1. Bilal and Sara

`F 2 1 3` A draft charge arrives from upstairs. It ends at the relay desk. Bilal has already taken the laces out of his shoes.

Which recommendation should accompany the findings?

1. Trace the order past Bilal to its beneficiary → The prosecutor requests the settlement register before signing.
2. Recommend charging only the messenger → A single-name charge goes into the morning bundle. Bilal calls his mother.

## 20 · What Remains

At sunrise Sara arrives with seventeen envelopes. Each contains a payslip and a blank line for an address. "If you find the money," she says, "please don't send it back to the office." Zain opens the last sealed register.

**Objective** Who received the diverted wages through the supplier?

1. **Settlement receipt** The three wage samples reached Kite Facilities account S14. S14 sent the full 10000 to account P9.
2. **Camera and draft** 02:32 pasted reply. 02:33 corrected desk frame. 02:34 transfer completed. Sara operated PC-04 under threat.
3. **Courier record** BK-0904 was collected separately. It held the audit backup. VX-8821 was the visible copy.
4. **Beneficial ownership** Certified register and bank return identify Faris Siddiqui as sole owner of P9 and controller of Kite Facilities.
5. **Order timeline** 01:19 print. 01:38 relay. 02:37 shared login. The last event has no verified operator.
6. **Workers' roll** Seventeen workers authorize a redacted release of both archive halves. On the reverse are seventeen forwarding addresses.

**7 · Sara** The money should go back to the company.

Show 1 → That is the route it took last time. Use the addresses on the back.

**8 · Faris** I have never owned that account.

Show 4 → It was supposed to close before the audit. Who kept the return?

**Puzzle** How many minutes passed from the threat being sent to transfer completion? `P 56` From 01:38 to 02:00 is 22 minutes. Another 34 makes 56.

**Ayesha and hints**

- Follow the money one transaction beyond the supplier. The login is a different question.
- Compare records 1 and 4. Challenge Sara with record 1.
- Puzzle answer 56. File F 1 1 4.

**Findings**

1. Faris Siddiqui
1. Bilal
1. Sara Malik

`F 1 1 4` Zain puts the payment trail beside the signed order. He leaves one field empty, the name behind the 02:37 login. Ayesha reads it twice. "Good. We can live with a blank."

What should Zain do with the case?

1. Submit the findings and recommendation with a redacted copy → The independent panel opens the file.
2. Seal the inquiry pending identification of the R7 user → The file remains sealed.

## Endings in priority order

The first matching condition applies.

### Open file

**D 2 in chapter 20**

The register goes into a steel drawer. Every Friday Sara phones to ask if a name has appeared in the empty field. On the third Friday Zain finally tells her what he should have said at the start. The file may never identify that operator.

### The scapegoat

**D 2 in chapter 19**

Bilal signs the charge sheet. At the hearing his mother asks who paid for the second cup of tea. Nobody calls the director. A month later another worker gets a payslip from an empty office.

### Broken seal

**D 2 in both 7 and 14**

Two gaps in custody let the defense challenge the recorder and the recovered pages together. The panel orders a new examination. Sara saves her bus ticket for the next hearing. This time she asks for a receipt.

### No forwarding address

**D 2 in both 2 and 16**

The shared desk leaks the witness order. Sara remembers the first bulletin and withdraws her help. The bank inquiry proceeds without the family. Zain has their two statements and no safe way to call them back.

### Two hands

**D 1 in 2, 7, 12 and 16, plus record 6 inspected in 1, 4, 12 and 20**

Zoya matches the label, recorder index and contact sheet against her sealed duplicate. Using the workers' signed roll, the panel releases both halves with names redacted and freezes P9. Seventeen envelopes reach seventeen doors. At the last one Danish is waiting for Sara. She hands him the string of a paper kite. For once neither of them has to let go.

### The Black Ledger

**All other submissions**

The panel clears Sara of planning the theft, refers Faris for prosecution and opens a review of Kamran and Zain. P9 is frozen. Sara sits beside Zain at the post office while he addresses the first envelope. There are sixteen more to go.


## Additional callback lines

- Chapter 9, Kamran challenged after examining chapter 4 record 5. Zain opens the old clerk record. Kamran asks him to close it before anyone sees the amendment.
- Chapter 16, Ayesha challenged after examining chapter 12 record 6. Ayesha recognizes the chalkboard. “Two hands. Ask them separately when the time comes.”
- Chapter 20, Sara challenged after examining chapter 12 record 6. Sara taps the photograph. “Did you read the back of our roll too?”
