# The Black Ledger · Complete playable script

**Spoilers for all 20 chapters.** Use [PLAY.txt](PLAY.txt) for a spoiler-free start.

You direct Zain Mirza, an independent investigator in Lahore. Ayesha Noor works alongside him. Every chapter has two people to question. The follow-up printed first is the one that changes the account. Expand a character's other responses to rehearse the interview. The finding requires one corrected account, the bench analysis and both cited records. In chapter 2 Sara must respond.

# Act I · The Midnight Breach

## 1 · The open session

**Finance floor  /  Nexora, Lahore**

03:17 AM. Zain Mirza finds a dismissal letter in the finance printer. The name at the top is Ali Khan, the analyst who normally sits here. Ali is still outside in the rain, waiting for someone to let him back in.

Ayesha Noor, your partner, calls. 'At 02:34 a restricted file called ACQUISITION.ZIP left PC-04 under Ali's name. HR thinks he stole it. Before they sack him, find out how it left. I'll handle HR.'

**Question** How did the archive leave Ali's computer?

1. **PC-04 / session** 02:10  The ALI.K session resumed at the keyboard. No new password or sign-in. This same session began at 18:40.
2. **Lobby / frame 810** 23:58  Ali leaves carrying a blue folder. This camera cannot see the east door.
3. **Device log** 02:15  Removable drive VX-8821 attached as E: on PC-04. No second attachment on this station.
4. **Copy receipt** 02:34  PC-04 completed a local copy of ACQUISITION.ZIP to VX-8821. 842 MB written.
5. **Printer queue** 03:02  Pending disciplinary action. Author: Director's office. Basis: account name. The first guard report was logged at 03:09.
6. **Desk photograph** An empty coffee cup hides a yellow adhesive label. On the underside Zain reads '47 / DO NOT RETIRE'. He photographs it.

### Ali · Account holder

**Zain** Ali, what did you do before leaving your desk?

**Ali** I signed out before I went downstairs. I remember reaching for the mouse.

**Show PC-04 / session** → Ali looks down. 'The printer froze. I went for help and left the session open. I thought I would be gone a minute.'

<details>
<summary>Five other reactions</summary>

- **Lobby / frame 810** That's me with the blue folder. I left the building. You'd need the session history to see what I did at my desk.
- **Device log** I didn't take a drive upstairs. Does that device log tell you whose hand put it in?
- **Copy receipt** That's my machine, yes. Check whether anyone had to enter my password at that hour.
- **Printer queue** They're firing me? I found out from you, just now. Can I keep a copy of that?
- **Desk photograph** I stick my notes on the monitor. Whoever wrote that wanted it out of sight.

</details>

### Bilal · Night guard

**Zain** Bilal, how did management learn about the copy?

**Bilal** I rang management at 03:09. That was the first they knew of it.

**Show Printer queue** → 'Then how did they print that before I called?' Bilal looks up at the dome camera.

<details>
<summary>Five other reactions</summary>

- **PC-04 / session** I can't see the finance screens from the gate. Whose name was on the alert?
- **Lobby / frame 810** I remember the blue folder. Ali asked if the last bus had gone. That was hours before my report.
- **Device log** A drive wouldn't set off the lobby alarm. My first alert was about the file.
- **Copy receipt** I saw that time in the alert. I rang upstairs later. Check the queue if you want to know who knew first.
- **Desk photograph** Forty-seven? Our incident numbers start with a letter. Try personnel.

</details>

### Analysis and decision

How many whole minutes passed between drive attachment and copy completion? **19** · 02:34 minus 02:15 gives a 19-minute window.

Hints

- Find the USB device log and copy receipt.
- Match the drive ID on the two logs. Count forward from attachment to completion.

**Ayesha** I checked the print service. It runs independently of Ali's login. His account could stay open without printing anything.

1. Ali must have entered his password
1. Someone used an existing session for a local USB copy
1. The file was sent by email

**Finding 2** · PC-04 / session + Copy receipt

The file went to a USB drive through Ali's open session. We still need to identify the operator. A guard hands Zain a still. A woman sits in Ali's chair. A phone glows against her cheek.

Kamran, the inquiry director, wants the machine back. Which record should Zain preserve first?

1. Preserve the original camera reel
2. Secure a signed copy of the premature dismissal notice

## 2 · The woman in the footage

**Interview room  /  Finance**

**Previous choice 1** The guard recognizes Sara Malik, who signs out the office drives. She asks Zain to shut the door. 'Is my brother Danish in trouble too?' she asks.

The original reel shows her waiting for a call. The recorder runs behind the office clock.

**Previous choice 2** The guard recognizes Sara Malik, who signs out the office drives. She asks Zain to shut the door. 'Is my brother Danish in trouble too?' she asks.

The signed notice is safe. Ayesha salvaged two frames before the recorder rotated. The recorder runs behind the office clock.

**Question** Who was at the mouse during the copy? Ali's name is still on the screen.

1. **Camera calibration** At 03:00 master time CAM-04 displayed 02:56. The offset was constant. CAM-03 uses master time.
2. **CAM-04 / frame 2771** 02:29 camera time. Sara Malik alone at PC-04, hand on mouse. Copy dialog shows VX-8821. The office mirror shows no one else.
3. **East entrance** 01:45 master. Sara's badge opened the door. 01:52 master. CAM-03 shows Sara entering finance alone.
4. **Device register** 18:30 previous evening. Sara signed out VX-8821. The next line on the scan is cropped.
5. **Transfer event** 02:34 master. The same copy shown in frame 2771 completes from PC-04 to VX-8821.
6. **Preserved evidence** **Previous choice 1** Original audio: 'He said he would call me when the light went out.' Sara looks towards the recorder.

**Previous choice 2** Signed notice: the office requested immediate reassignment of the employee number after dismissal.

### Sara · Drive custodian

**Zain** Sara, when were you last inside finance?

**Sara** I left at nine. I never went back.

**Show CAM-04 / frame 2771** → 'Stop there. That is my brother's number on the screen. If I tell you what I did, will you find Danish?'

<details>
<summary>Five other reactions</summary>

- **Camera calibration** Four minutes would hardly get me across the car park. Do you have a picture of the desk?
- **East entrance** My card was in my coat. Are you asking about my card or about me?
- **Device register** Yes, I signed for the drive before dinner. I put it in my coat pocket.
- **Transfer event** That's the serial number, all right. I want to see what your camera caught.
- **Preserved evidence** I want to know how many people have seen what you kept before I say anything else.

</details>

### Hamza · Camera technician

**Zain** Hamza, could this frame show the transfer in progress?

**Hamza** The picture is five minutes too early.

**Show Camera calibration** → 'Four minutes slow. So the camera saw the copy one minute before it completed. I was reading raw time.'

<details>
<summary>Five other reactions</summary>

- **CAM-04 / frame 2771** I read 02:29 off that corner. The wall clock isn't in the picture.
- **East entrance** CAM-03 has its own clock. I need a comparison taken on CAM-04.
- **Device register** I maintain the recorder. The sign-out sheet is kept by stores.
- **Transfer event** I used 02:34 as my end point. The other clock is the one I haven't checked.
- **Preserved evidence** You can preserve every frame and still read the time wrong. Get me a clock test.

</details>

### Analysis and decision

What master time corresponds to frame 2771? Use HH:MM. **02:33** · Add four minutes to the camera reading. The transfer was still running.

Hints

- Compare the clocks before reading the desk frame.
- Compare both readings at 03:00. Move the frame forward by the same difference.

**Ayesha** I recovered the calibration sheet. Use master time for your conclusion. The camera timestamp itself stays unchanged.

1. Sara operated the copying workstation
1. Ali operated it because his name appears
1. Sara planned the entire breach

**Finding 1** · CAM-04 / frame 2771 + Transfer event

Sara lets go of the phone. 'They told me to take the files out, or my brother would pay for what they found in payroll.'

Zain can promise discretion or put her statement on the official channel.

1. Keep the promise and contact Sara privately
2. Record her name on the shared incident channel

## 3 · The message

**Evidence bench  /  Sara's phone**

**Previous choice 1** A phone vibrates inside the evidence bag. Zain reads the contact name twice. Danish Malik. Sara gives him the original conversation. 'You kept your word.'

The last draft claims the files were already on the drive two minutes before the copy finished. Was there another transfer?

**Previous choice 2** A phone vibrates inside the evidence bag. Zain reads the contact name twice. Danish Malik. Sara saw her name in the incident bulletin. She refuses another call. Ayesha retrieves the recipient's archived copy.

The last draft claims the files were already on the drive two minutes before the copy finished. Was there another transfer?

**Question** Sara says someone threatened her brother. Why did her draft claim success before the copy finished?

1. **Message M19** 01:38  Display name: Danish. 'Take the drive. Delete the records. Or your brother answers for payroll.' The message came through a company relay.
2. **Three saved drafts** 01:57 I cannot do this.
02:18 I have access.
02:32 The files are on the drive. I will bring it tomorrow.
Last edit: paste from template 61. No delivery receipt.
3. **Receipt attachment** receipt.jpg / first bytes 50 4B 03 04. Indexing is paused pending type identification.
4. **Signature guide** JPEG begins FF D8 FF. PDF begins 25 50 44 46. ZIP begins 50 4B 03 04.
5. **Order 61 / carbon copy** 01:19  Printed instruction: paste this reply while copying. 'The files are on the drive. I will bring it tomorrow.' The author field was torn off.
6. **Personal thread** **Previous choice 1** Sara: 'Danish called me Little Kite. He never used my name.' A photo shows his badge NX-0047.

**Previous choice 2** The archive omits family photographs. A payroll reference remains: NX-0047.

### Zoya · Payroll analyst

**Zain** Zoya, does the early draft mean there was a second copy?

**Zoya** That draft is proof somebody finished earlier.

**Show Three saved drafts** → 'A paste? Then I was wrong. The carbon paper tray might still have the instruction underneath.'

<details>
<summary>Five other reactions</summary>

- **Message M19** The sender tells her what to do. I want to see what she actually typed back.
- **Receipt attachment** A picture won't tell me if she wrote the whole sentence herself. Did the editor keep changes?
- **Signature guide** I can read payroll codes better than file headers. Let me see the draft history.
- **Order 61 / carbon copy** Those are the same words. Did she type them or paste them? The editor should say.
- **Personal thread** I'd have to look up that number in payroll. It won't time a file transfer.

</details>

### Bilal · Night guard

**Zain** Bilal, who sent the threat to Sara?

**Bilal** If the phone says Danish, it must be Danish.

**Show Message M19** → 'We use that relay for switchboard shifts. The name stays the same when the duty officer changes.'

<details>
<summary>Five other reactions</summary>

- **Three saved drafts** Those are her replies. Show me what came in before she started them.
- **Receipt attachment** The attachment doesn't give me a sender. Is the original message still there?
- **Signature guide** Our desk manual covers outgoing calls. I don't recognize those file codes.
- **Order 61 / carbon copy** The author line's gone. I can tell you more if you have the incoming message.
- **Personal thread** A family thread and an incoming threat can display the same name. Where did the threat come from?

</details>

### Analysis and decision

Which container matches receipt.jpg? Enter JPEG, PDF or ZIP. **ZIP** · The ZIP header contradicts the extension. Inside, the index lists NX-0047 and a recorder backup.

Hints

- Read the two attachment records side by side.
- Match the first four bytes to the guide. A filename can be changed.

**Ayesha** The drafts never left the machine. Look for what someone wanted Sara to say, and when those words first existed.

1. Danish personally wrote the threat
1. A second successful copy is proven
1. A prewritten reply was pasted before completion

**Finding 3** · Three saved drafts + Order 61 / carbon copy

Ayesha reads the personnel record aloud. 'Danish Malik. Status: deceased. Eight months ago.' Sara's last message arrives: 'Who was I talking to?'

Only one request can reach the night clerk before shift change.

1. Preserve the relay routing history
2. Request the original personnel amendment

## 4 · The impossible login

**Server archive  /  Terminal R7**

**Previous choice 1** Zain pins a badge photograph beside the personnel record. Both say NX-0047. A login under that number appears in the overnight activity log. Ayesha sends the preserved route. It ends at the company's own reception desk.

Kamran wants a name before he goes upstairs. 'Give me something I can say on camera.'

**Previous choice 2** Zain pins a badge photograph beside the personnel record. Both say NX-0047. A login under that number appears in the overnight activity log. Ayesha sends a personnel amendment. The signature belongs to a departmental stamp.

Kamran wants a name before he goes upstairs. 'Give me something I can say on camera.'

**Question** Nexora lists Danish as dead. His account just logged in. What did the system actually verify?

1. **Personnel file** NX-0047 / Danish Malik. Company status changed to deceased eight months ago. Civil confirmation field blank.
2. **Activity export** A forwarded spreadsheet says '02:37 Danish in office'. No device or source column. File digest ends 77AC.
3. **Signed server record** 02:37 master / successful authentication NX-0047. Session issued through shared terminal R7. No individual verification. Digest ends 9B42.
4. **Archive verification** Trusted fingerprint suffix 9B42. Copy A ends 77AC. Copy B ends 9B42. Shortened values are for this classroom puzzle only.
5. **Night clerk** **Previous choice 1** R7 sent M19 under a shared desk identity. Three people had access. Next lead: the duty roster.

**Previous choice 2** The death flag was entered in bulk with sixteen other records. Next lead: the original roster.
6. **Recorder index** The second line lists BK-0904. It is a backup drive for the recorder, not a second attachment on PC-04. Destination: Meridian House.

### Kamran · Inquiry director

**Zain** Kamran, how do you know Danish came back?

**Kamran** The spreadsheet puts Danish inside the building.

**Show Signed server record** → 'So the machine recorded an account and no face. Keep that sentence in your report.'

<details>
<summary>Five other reactions</summary>

- **Personnel file** I saw that status too. That's why I wanted an explanation of the login.
- **Activity export** Yes, that's the sheet they handed me. Is there a record straight from the machine?
- **Archive verification** A matching file is a start. Read me the authentication line in that copy.
- **Night clerk** Take the clerk's statement separately. I want the original sign-in event.
- **Recorder index** You're asking me about a drive when I've got a man on a spreadsheet. Show me what generated the row.

</details>

### Ayesha · Investigator

**Zain** Ayesha, how sure are we about the death notice?

**Ayesha** My first instinct was to call the family.

**Show Personnel file** → 'An internal flag with no civil confirmation. I will check who filed it before I make that call.'

<details>
<summary>Five other reactions</summary>

- **Activity export** Someone typed his name into that sheet. I'd rather see what personnel actually filed.
- **Signed server record** That tells me his account worked. Where did the death notice come from?
- **Archive verification** We can compare these two files. We still need the basis for calling his family.
- **Night clerk** I'll get the clerk's original paperwork. Let's read Danish's own file first.
- **Recorder index** That's a promising address for the backup. I'm still missing a civil confirmation.

</details>

### Analysis and decision

Which copy matches the trusted fingerprint suffix? Enter A or B. **B** · Only B matches this exercise's reference. A matching record still cannot identify a person.

Hints

- Read the archived fingerprint before trusting a forwarded file.
- Compare the trusted suffix against both labelled copies, character by character.

**Ayesha** The system checked credentials. It has no way to recognize Danish's face. Check the supplied fingerprint before you trust the export.

1. Danish has been proved alive
1. NX-0047 authenticated after the recorded death. Operator unknown
1. Sara used the account

**Finding 2** · Personnel file + Signed server record

Zain writes two lines. One records the login. The other leaves the operator blank. For the first time all night, Kamran has nothing to add.

Where should the unredacted lead go?

1. Keep it with Ayesha under restricted review
2. Send the lead to the shared investigation team

# Act II · The Puppeteer

## 5 · The Dead Man's Phone

**Telephone exchange  /  Desk R7**

"You found my account. Now find out who declared me dead." The call ends before Zain can ask the caller his name. At the exchange, a repairman is winding red thread around a cracked receiver. Sara says Danish did that to all his things. The repairman says half the city does it.

**Question** A login gave us an account. Trace the threatening message M19 to the line that carried it.

1. **Call receipt** The incoming call used a public extension. No speaker verification.
2. **Carrier slip** Danish's SIM was retired on 12 April. Service never resumed.
3. **Contact cache** The display label DANISH is stored on Sara's phone against several endpoints.
4. **Relay ledger** M19 originated on company desk R7. The relay copied the contact label into the message.
5. **Relay clock** The clock reads 01:44 for M19. It runs six minutes fast.
6. **Repair ticket** Red thread supplied in bulk to the entire exchange.

### Sara · Recipient

**Zain** Sara, how did you recognize your brother?

**Sara** I knew it was him when I saw the name.

**Show Contact cache** → I saved the help desk under his name so I could reach him on shift. I forgot about that.

<details>
<summary>Five other reactions</summary>

- **Call receipt** I didn't recognize that extension. I recognized the name on my screen.
- **Carrier slip** They cut his line off? Why would my phone still show his name?
- **Relay ledger** We used to call each other through reception. I don't remember how I saved it.
- **Relay clock** I checked the name before I looked at the time. Can you open my contacts?
- **Repair ticket** He tied red thread round my schoolbag too. I wouldn't swear it was his.

</details>

### Operator · Switchboard

**Zain** Which number carried M19?

**Operator** It came from his SIM.

**Show Carrier slip** → I was reading the subscriber field. The number was retired. Check our company gateway.

<details>
<summary>Five other reactions</summary>

- **Call receipt** That's a voice call. I thought you were asking about a message.
- **Contact cache** I can't see her address book from here. We keep separate subscriber records.
- **Relay ledger** R7 is a relay. I need to check whether that mobile line was still active.
- **Relay clock** Our old clock runs fast, yes. The carrier keeps the service dates.
- **Repair ticket** That repair crew works on every desk in the hall.

</details>

### Analysis and decision

What was the master time for M19 in HH:MM? **01:38** · Subtract six minutes from the relay reading.

Hints

- I checked the carrier history. The old name survived longer than the service.
- The relay runs ahead. Move its reading back six minutes.

**Ayesha** I checked the carrier history. The old name survived longer than the service.

1. Danish's active SIM
1. The company relay
1. A verified personal call

**Finding 2** · Carrier slip + Relay ledger

Zain writes R7 on the repair ticket. Underneath, he finds the pressure marks of a duty swap.

Who should hear the recording first?

1. Play it privately for Sara
2. Send a transcript to the shift office

## 6 · A Borrowed Voice

**Reception  /  Duty shift**

**Previous choice 1** Sara remembers a squeaking chair behind the caller.

The reception chair squeals when Zain sits down. A duty card still says Hamza. On the security monitor Bilal is taking a cup of tea from someone just outside the picture. Zain rewinds until the steam runs back into the cup.

**Previous choice 2** The office recognizes the relay's two-note chime.

The reception chair squeals when Zain sits down. A duty card still says Hamza. On the security monitor Bilal is taking a cup of tea from someone just outside the picture. Zain rewinds until the steam runs back into the cup.

**Question** M19 came from reception. Did the person who sent it also write the threat?

1. **Duty card** Hamza assigned to R7 until 02:00. Relief notes are on the reverse.
2. **Reception camera** 01:38 master. Bilal alone at R7 presses Send on a window marked M19.
3. **Lift ticket** Hamza made a recorded plant-room call from 01:35 to 01:43.
4. **Carbon copy** Order 61 contains the exact threat and a scripted reply. Printed at 01:19, before the relief shift began.
5. **Desk audit** M19 sent locally at 01:38. No remote session.
6. **Tea receipt** Two cups delivered by Naila. The second was paid for by the director's office.

### Bilal · Night guard

**Zain** Bilal, what did you do at the relay desk?

**Bilal** I didn't write those words.

**Show Reception camera** → I pressed send. Naila brought a sealed envelope and said it was a drill. I knew better.

<details>
<summary>Five other reactions</summary>

- **Duty card** Hamza's name was still up. Nobody changes those cards during a tea break.
- **Lift ticket** He could have been on another floor. Has anyone checked the camera over the chair?
- **Carbon copy** I recognize the crease in that paper. I never said I'd written it.
- **Desk audit** You know it was sent from the desk. Can you see who sat there?
- **Tea receipt** My cup had no sugar. Naila remembered. She was carrying something else too.

</details>

### Naila · Dispatch runner

**Zain** Naila, when did you receive Order 61?

**Naila** The dispatch order came after the message.

**Show Carbon copy** → I remember the envelope now. The printer had already folded it shut.

<details>
<summary>Five other reactions</summary>

- **Duty card** They hadn't turned the duty card round when I got there.
- **Reception camera** You can see a hand press Send. Can you tell when the paper was printed?
- **Lift ticket** Hamza asked me to take the tea up while he was away. He didn't give me the envelope.
- **Desk audit** I believe the sending time. It's the order of the paperwork I'm trying to remember.
- **Tea receipt** Two cups, yes. I had to tuck the envelope under my arm.

</details>

### Analysis and decision

How many minutes separated printing and sending? **19** · 01:38 minus 01:19 is nineteen minutes.

Hints

- The hand on the keyboard and the voice giving orders can belong to different people.
- Use the time printed on Order 61 and the master time on the camera.

**Ayesha** The hand on the keyboard and the voice giving orders can belong to different people.

1. Hamza sent it
1. Bilal invented the wording
1. Bilal sent prepared wording

**Finding 3** · Reception camera + Carbon copy

Bilal pulls the duty card from its sleeve. On the back a courier has drawn two rectangles. Only one has a tick.

How should Zain record Bilal's cooperation?

1. Use a protected witness code
2. Use his name in the dispatch inquiry

## 7 · The Second USB

**Meridian House  /  Loading bay**

**Previous choice 1** Bilal volunteers the courier's locker number.

A baggage carousel turns in the basement of Meridian House. There is no luggage on it. A grey tray makes the same journey every thirty seconds. On its third pass Zain notices a strip of tape precisely the width of a thumb drive.

**Previous choice 2** Naila releases a duplicate dispatch manifest.

A baggage carousel turns in the basement of Meridian House. There is no luggage on it. A grey tray makes the same journey every thirty seconds. On its third pass Zain notices a strip of tape precisely the width of a thumb drive.

**Question** The dispatch papers list another parcel. Was a second copy made at PC-04, or did the parcel come from elsewhere?

1. **Tray label** Parcel 61-B. Recorder room. The courier signed for it at 02:36.
2. **Client receipt** VX-8821 received 842 MB on PC-04 at 02:34.
3. **Full register** Parcel 61-B contains BK-0904. The other line assigns VX-8821 to Sara.
4. **Intake table** A = VX-8821 / 71B0. B = BK-0904 / 4AF9. Classroom digest suffixes only.
5. **Recorder reference** The independent recorder's signed digest ends 4AF9. Match this against the intake table.
6. **Dispatch note** The handover point is chair 17 in the employee waiting room.

### Courier · Parcel courier

**Zain** Where did you collect the two packages?

**Courier** Both packages came from finance.

**Show Tray label** → The second was already sealed when I got to the recorder room.

<details>
<summary>Five other reactions</summary>

- **Client receipt** I signed for parcels, never for megabytes. I can show you where I picked them up.
- **Full register** Those are the contents. The pickup room is on the tray label.
- **Intake table** A and B were already sealed. The labels outside were all I had.
- **Recorder reference** I didn't see a recorder running. I remember the name of the room.
- **Dispatch note** Chair 17 was the drop. You asked where I started.

</details>

### Hamza · Camera technician

**Zain** Hamza, how many devices did you see on the register?

**Hamza** The cropped register only showed one device.

**Show Full register** → The missing line is our independent recorder backup. It runs even when the desktop is off.

<details>
<summary>Five other reactions</summary>

- **Tray label** That gives a room and a parcel number. What was inside it?
- **Client receipt** That's the one I saw. The scan ended right after Sara's line.
- **Intake table** Two items reached intake. I want to see the missing part of the dispatch page.
- **Recorder reference** That's our recorder reference. Does it appear on the full register?
- **Dispatch note** I never went to the waiting room. I was upstairs checking the recorder.

</details>

### Analysis and decision

Which intake item matches the signed reference, A or B? **B** · The supplied reference and item B both end in 4AF9.

Hints

- Match the parcel number first. Then compare the supplied fingerprints.
- Find the signed reference in the intake table. Check both the item and the suffix.

**Ayesha** Match the parcel number first. Then compare the supplied fingerprints.

1. BK-0904 carried the recorder backup
1. Both drives came from PC-04
1. VX-8821 held the backup

**Finding 1** · Full register + Recorder reference

Ayesha finds a voice memo indexed to chair 17. The woman on it says, "They only pay me when I don't come to work."

How will the recorder travel?

1. Seal the original and examine a copy
2. Borrow the unsealed original for a quick review

## 8 · Empty Chair

**Waiting room  /  Chair 17**

**Previous choice 1** An independent seal preserves the recorder's history.

Chair 17 has a cardigan draped over its back. A paper cup beside it is still warm. The receptionist says the woman left in an ambulance. There is no ambulance on the street camera. Zain finds a child's drawing under the cup.

**Previous choice 2** The courier refuses to certify the gap in custody.

Chair 17 has a cardigan draped over its back. A paper cup beside it is still warm. The receptionist says the woman left in an ambulance. There is no ambulance on the street camera. Zain finds a child's drawing under the cup.

**Question** The parcel was meant for the visitor in chair 17. Was she taken to hospital, or can we place her somewhere else?

1. **Visitor book** Visitor M-17 arrived at 05:10. A receptionist added 'hospital' later in blue ink.
2. **Exit camera** 05:26. A woman matching the visitor walks unassisted into the staff lift.
3. **Lift history** 05:26 staff lift goes directly from reception to payroll floor 6. No other stop.
4. **Street camera** No ambulance entered the forecourt. The rear door is outside the frame.
5. **Drawing** Seventeen little windows and a kite. Initials M.A. on the reverse.
6. **Clinic desk** No admission under the visitor's name. Unregistered patients remain possible.

### Receptionist · Front desk

**Zain** What state was the visitor in when she left?

**Receptionist** She couldn't walk.

**Show Exit camera** → She asked me to say that. She was afraid of the man waiting by the front door.

<details>
<summary>Five other reactions</summary>

- **Visitor book** That's my handwriting in blue. I added it after she left.
- **Lift history** A lift can carry a chair too. Did anyone see her get in?
- **Street camera** There's another entrance out back. That's what I thought they'd used.
- **Drawing** She kept folding that drawing until it would fit under the cup.
- **Clinic desk** I never called the clinic myself. I wrote down what she told me.

</details>

### Porter · Lift porter

**Zain** Which floor did the lift reach?

**Porter** The lift stopped in the car park.

**Show Lift history** → I was looking at yesterday's maintenance screen.

<details>
<summary>Five other reactions</summary>

- **Visitor book** The book is filled in by the front desk. I work from the lift panel.
- **Exit camera** That's the staff lift. The indicator is just outside that shot.
- **Street camera** The street camera doesn't cover the lift shaft. Have you got the trip history?
- **Drawing** She was holding that when she asked which lift avoided the lobby.
- **Clinic desk** Nobody rang me from a clinic. Check what the lift controller recorded.

</details>

### Analysis and decision

How many minutes passed between arrival and the lift trip? **16** · The visitor book reads 05:10 and the camera reads 05:26.

Hints

- The lift log covers the whole trip. The street camera covers only one entrance.
- Start with the visitor's arrival and stop when she enters the lift.

**Ayesha** The lift log covers the whole trip. The street camera covers only one entrance.

1. Hospital
1. Payroll floor
1. An unknown ambulance

**Finding 2** · Exit camera + Lift history

In the lift mirror someone has written 0047 in soap. The doors open on a floor of empty desks. Every attendance light is green.

Who searches payroll with Zain?

1. Invite Ayesha to examine the originals
2. Request a supervisor's inventory

# Act III · The Missing Names

## 9 · Employee 47

**Payroll floor  /  Staff files**

**Previous choice 1** Ayesha recognizes the old payroll template.

The payroll clerk brings Danish's personnel jacket in a kitchen freezer bag. A pipe burst last winter, she says. The certificate at the front is perfectly dry. The sheet behind it has a tide mark through the date.

**Previous choice 2** A supervisor supplies an inventory signed at dawn.

The payroll clerk brings Danish's personnel jacket in a kitchen freezer bag. A pipe burst last winter, she says. The certificate at the front is perfectly dry. The sheet behind it has a tide mark through the date.

**Question** The missing visitor left a note in Danish's file. What happened to his wages after the company marked him dead?

1. **Personnel jacket** An internal amendment marks NX-0047 deceased. No certificate number.
2. **Batch log** Job B17 replaced seventeen active statuses with deceased at 23:10.
3. **Civil reply** No matching registration found in the supplied district search. Other districts were not checked.
4. **Payroll run** NX-0047 remained payable after B17. Twelve transfers cleared.
5. **Approval slip** The department stamp was applied to an entire stack at once.
6. **Margin note** Mariam Ali, visitor M-17, wrote 'Ask where the change goes' beside the first transfer.

### Clerk · Payroll clerk

**Zain** When did the transfers to Danish stop?

**Clerk** We stopped payment as soon as the flag changed.

**Show Payroll run** → Those were supposed to be reversals. They cleared as wages.

<details>
<summary>Five other reactions</summary>

- **Personnel jacket** That's the status we acted on. The payment run is a separate system.
- **Batch log** I processed the change in a batch. Did the bank clear anything afterwards?
- **Civil reply** We weren't given a district certificate. We received an internal instruction.
- **Approval slip** That stamp authorized the status changes. I don't run the bank account.
- **Margin note** She wanted the very first transfer. I told her to get a copy of the payroll run.

</details>

### Kamran · Inquiry director

**Zain** Kamran, how many records had this problem?

**Kamran** One typo is all we have.

**Show Batch log** → Seventeen? Send me the list before you show anyone else.

<details>
<summary>Five other reactions</summary>

- **Personnel jacket** You're showing me one jacket. Pull up the job that changed it.
- **Civil reply** One district can't settle this. How many records did our office change?
- **Payroll run** Twelve payments to one account could still be one mistake. Show me how many names changed.
- **Approval slip** We stamp bundles every day. What was the size of this one?
- **Margin note** Mariam kept asking questions about the money. I'm asking about the personnel job.

</details>

### Analysis and decision

How many accounts besides Danish's changed in B17? **16** · One of the seventeen is NX-0047.

Hints

- The civil search was limited. The pay history is stronger evidence of a process failure.
- Count everyone in B17, then take Danish out of that count.

**Ayesha** The civil search was limited. The pay history is stronger evidence of a process failure.

1. Payments to a flagged employee record
1. Verified death benefits
1. Attendance in person

**Finding 1** · Personnel jacket + Payroll run

Zoya gives Zain three slips she has kept in her purse. She has carried them for eight months.

Which trail should be copied first?

1. Copy the batch history
2. Copy the payment approvals

## 10 · Ghost Payroll

**Accounts  /  Settlement desk**

**Previous choice 1** The batch history reveals a nightly sweep.

Zoya places three bus tickets on the desk. "Pretend these are bank accounts." She moves coins between them until every ticket is empty. Then she opens her other hand. All the coins are there.

**Previous choice 2** The approvals show the same counterparty code.

Zoya places three bus tickets on the desk. "Pretend these are bank accounts." She moves coins between them until every ticket is empty. Then she opens her other hand. All the coins are there.

**Question** Wages kept clearing. Follow three sample payments past midnight to find who received them.

1. **Payment extract** Three sample accounts receive 4000, 3500 and 2500 rupees.
2. **Sweep log** At midnight all three balances move to settlement ID S14. No employee withdrawal.
3. **Expense memo** A proposed bank fee of 100 rupees was rejected before processing.
4. **Settlement directory** S14 belongs to Kite Facilities, a supplier. It is not an employee account.
5. **Personal account** No individual beneficiary is listed in this settlement extract.
6. **Snapshot index** Two copies of the payroll ledger were stored under the label Archivist.

### Zoya · Payroll analyst

**Zain** Zoya, who could spend the wages once they cleared?

**Zoya** We were supposed to pay individuals.

**Show Sweep log** → At midnight their pay went to a supplier. I started keeping snapshots.

<details>
<summary>Five other reactions</summary>

- **Payment extract** Those were the correct starting amounts. Follow what happened at midnight.
- **Expense memo** The fee proposal was rejected. I kept a copy in case someone tried that explanation.
- **Settlement directory** That's a supplier. Did the balances actually go there?
- **Personal account** An empty beneficiary field bothers me too. Let's check the movements.
- **Snapshot index** I kept that index off the network. I'd like to show you why first.

</details>

### Accountant · Accounts office

**Zain** Why do the employees have nothing left?

**Accountant** The difference is a service fee.

**Show Expense memo** → Then somebody used a rejected proposal as cover.

<details>
<summary>Five other reactions</summary>

- **Payment extract** Those are gross payments. Where is the fee memo?
- **Sweep log** The balances moved together. I was told the charges were approved.
- **Settlement directory** A supplier may charge for services. I need the approval page.
- **Personal account** No individual name there. The fee would be in the expense file.
- **Snapshot index** I've seen that word on envelopes, never on an invoice.

</details>

### Analysis and decision

How many rupees reached S14 from the three samples? Use digits. **10000** · All three payments were swept. The rejected fee did not apply.

Hints

- Separate the account owner from the person who ultimately controls it.
- Add the three deposits in rupees. Check whether the proposed fee ever applied.

**Ayesha** Separate the account owner from the person who ultimately controls it.

1. With the clerk personally
1. In three cash withdrawals
1. In a supplier settlement account

**Finding 3** · Sweep log + Settlement directory

Every supplier address points to a different office. The postman laughs when he sees the list. "They all fit in the same letterbox."

How should the address check proceed?

1. Use the public tenancy register
2. Meet the caretaker in person

## 11 · Seventeen Empty Offices

**Meridian House  /  Floor one**

**Previous choice 1** The register lists one collection box.

The brass plates at Meridian House run from 101 through 117. Behind each door there is only a shallow cupboard. The caretaker has been paid for years to dust the plates every Tuesday.

**Previous choice 2** The caretaker hands over a common mail key receipt.

The brass plates at Meridian House run from 101 through 117. Behind each door there is only a shallow cupboard. The caretaker has been paid for years to dust the plates every Tuesday.

**Question** Kite Facilities received the wages. Seventeen firms use its building. What do they actually share?

1. **Tenancy register** Units 101 through 117 inclusive are correspondence addresses with no occupied rooms.
2. **Electricity record** The entire corridor shares one lighting circuit.
3. **Collection sheet** All seventeen unit numbers use box K14, collected under one authorization.
4. **Business cards** Seventeen different trading names. Three use an identical fax number.
5. **Authority letter** Kite Facilities acts as mail agent. Agency alone does not establish ownership.
6. **Lost property** An old team photograph was tucked into the K14 envelope.

### Caretaker · Building caretaker

**Zain** Who works behind these doors?

**Caretaker** There are seventeen full offices upstairs.

**Show Tenancy register** → They pay for addresses. The desks in the brochure were rented for a day.

<details>
<summary>Five other reactions</summary>

- **Electricity record** I switch on the whole passage with one key. Cheaper that way.
- **Collection sheet** Post goes downstairs. We don't let the postman into the units.
- **Business cards** I polish all those nameplates. I've never met the people on half the cards.
- **Authority letter** Kite pays me to open up. The lease book will tell you what they rented.
- **Lost property** That photograph came out of a mail envelope. I'm in charge of the doors.

</details>

### Postman · Post room

**Zain** How do you separate deliveries for seventeen firms?

**Postman** Different people pick up each letter.

**Show Collection sheet** → Separate envelopes, yes. I put them all in the same locked box.

<details>
<summary>Five other reactions</summary>

- **Tenancy register** Seventeen door numbers, yes. Look at my collection sheet to see who takes the letters.
- **Electricity record** I'm gone before the corridor lights come on.
- **Business cards** I sort by the firm printed on the envelope. Pickup is logged separately.
- **Authority letter** An agent can collect at several boxes. Check where I left the letters.
- **Lost property** I don't open what I deliver. That one was already torn.

</details>

### Analysis and decision

How many numbered units are in the inclusive range? **17** · 117 minus 101 plus one includes both endpoints.

Hints

- Common mail handling is a lead. Ownership requires separate evidence.
- Include both the first and last unit in the count.

**Ayesha** Common mail handling is a lead. Ownership requires separate evidence.

1. All tenants are criminals
1. The addresses share a collection point
1. The same person owns every firm

**Finding 2** · Tenancy register + Collection sheet

In the photograph Danish stands beside a woman with her face cut away. A reflection in the window still shows her badge.

Where should Zain take the photograph?

1. Scan it under witness supervision
2. Ask the photographer for a duplicate

## 12 · The Photograph

**Photo lab  /  Box K14**

**Previous choice 1** The witnessed scan retains the window reflection.

Ayesha holds the print against the light. "Look at the window, not the hole." A badge hangs backwards in the reflection. Zain recognizes the habit of wearing it inside out. Zoya did that whenever she crossed the factory floor.

**Previous choice 2** The photographer sends the original contact sheet.

Ayesha holds the print against the light. "Look at the window, not the hole." A badge hangs backwards in the reflection. Zain recognizes the habit of wearing it inside out. Zoya did that whenever she crossed the factory floor.

**Question** A photograph was hidden in the shared mailbox. Who helped Danish leave payroll copies there?

1. **Photo inventory** The print is dated before Danish disappeared. Its date cannot establish later survival.
2. **Window enlargement** Reflected badge digits read 620. The image is horizontally mirrored.
3. **Staff register** Badge 026 was assigned to Zoya. Badge 620 belonged to a contractor.
4. **Archive receipt** Danish and the holder of badge 026 jointly deposited payroll snapshots in box K14.
5. **Press clipping** The factory opened two years before the employment amendment.
6. **Contact sheet** A chalkboard behind the team reads 'Two copies. Two hands.'

### Zoya · Payroll analyst

**Zain** Zoya, did you ever work directly with Danish?

**Zoya** I hardly knew Danish.

**Show Archive receipt** → We took turns keeping the ledger. He worried that a single copy could be changed.

<details>
<summary>Five other reactions</summary>

- **Photo inventory** We were both at the factory that year. So was half the neighbourhood.
- **Window enlargement** I used to turn my badge round to keep oil off it.
- **Staff register** That's my number. It says nothing about who signed with me.
- **Press clipping** The factory was already open when I arrived. Danish worked a different shift.
- **Contact sheet** We took turns writing on that board. Did you find anything with both our names?

</details>

### Ayesha · Investigator

**Zain** Ayesha, whose badge is in the photograph?

**Ayesha** I thought the badge belonged to a contractor.

**Show Window enlargement** → I forgot the window reversed it. Check the leading zero.

<details>
<summary>Five other reactions</summary>

- **Photo inventory** The date only tells us when the picture was taken. Can we enlarge the window?
- **Staff register** I looked up 620. Now I'm wondering which way round the picture was.
- **Archive receipt** I have the deposit names. I want to see if that badge actually matches.
- **Press clipping** That narrows the year. I need the detail in the glass.
- **Contact sheet** Two hands sounds like a rule they made. Let's find the badge first.

</details>

### Analysis and decision

Read the badge in its original direction. Keep all three digits. **026** · The mirror reverses 620 to 026.

Hints

- Resolve the badge against the directory before trusting a familiar face.
- Read the reflected digits in reverse order. Keep any leading zero.

**Ayesha** Resolve the badge against the directory before trusting a familiar face.

1. Zoya
1. The contractor
1. The photographer

**Finding 1** · Staff register + Archive receipt

Zoya asks to see the last page of Zain's old report. "You signed for our envelope. Why is the page count different now?"

Where should Zain keep the scan?

1. Give a sealed duplicate to Zoya
2. Keep the only working copy in the bureau

# Act IV · The Investigator

## 13 · Someone Is Watching

**Inquiry bureau  /  Desk 12**

**Previous choice 1** Zoya agrees to compare her duplicate later.

Zain's desk phone rings. A man's voice reads the last sentence of a note Zain has just typed. Across the room the blinds are closed. Ayesha turns his monitor towards the wall. The caller keeps reading.

**Previous choice 2** The bureau logs a single copy in its own cabinet.

Zain's desk phone rings. A man's voice reads the last sentence of a note Zain has just typed. Across the room the blinds are closed. Ayesha turns his monitor towards the wall. The caller keeps reading.

**Question** A caller knows the words Zain just typed about K14. Trace how a private note left this desk.

1. **Phone log** Extension 12 received a call at 10:18. Caller ID withheld.
2. **Print queue** 10:14. A live transcript of desk 12 went to review channel Q8. The line about the envelope is present.
3. **Window camera** The blinds remained closed from 10:00 until noon.
4. **Channel directory** Q8 is the internal review room. Its printer serves multiple supervisors.
5. **Service order** Automatic review copies were enabled at 09:57. The order bears a departmental stamp.
6. **Wastebasket** A torn receipt reads 'K14 / three pages'. The case file contains two.

### Technician · Print technician

**Zain** Did another printer receive my note?

**Technician** Nobody printed your note.

**Show Print queue** → I only checked the local tray. A copy went upstairs.

<details>
<summary>Five other reactions</summary>

- **Phone log** I can check a printer queue, not a withheld number.
- **Window camera** Closed blinds wouldn't stop a print job. Did you keep the queue?
- **Channel directory** Q8 can take jobs from this floor. Was yours one of them?
- **Service order** That setting routes copies automatically. I need a record of this particular job.
- **Wastebasket** A torn slip could be from any printer. Look up the sentence you remember.

</details>

### Kamran · Inquiry director

**Zain** Kamran, who can read material in Q8?

**Kamran** That room is mine alone.

**Show Channel directory** → Three deputies have keys. I wanted you to stop asking them questions.

<details>
<summary>Five other reactions</summary>

- **Phone log** You think I rang you? There's no extension on that line.
- **Print queue** So a copy came upstairs. Who do you think was allowed to read it?
- **Window camera** Those are your windows. My room is on another floor.
- **Service order** A department stamp won't tell you who can open the door.
- **Wastebasket** Ask the archive about the page count. You're here about access to my room.

</details>

### Analysis and decision

How many minutes before the call did the transcript enter the queue? **4** · The queue received the note at 10:14 and the call came at 10:18.

Hints

- Trace the output channel before naming the caller.
- Compare the print queue with the incoming call in the same hour.

**Ayesha** Trace the output channel before naming the caller.

1. The street
1. The review room
1. Only on Zain's monitor

**Finding 2** · Print queue + Channel directory

In the warm tray upstairs lies a page headed K14. The first line is in Zain's handwriting. The last line is missing.

Who should verify the page count?

1. Ask the archive registrar
2. Ask Zoya to check the deposit stub

## 14 · Altered Evidence

**Records vault  /  File C**

**Previous choice 1** The registrar breaks a wax seal in front of two witnesses.

The archive smells of damp cardboard. On the wall a notice warns against removing staples. Zain counts two holes in the first page and four in the second. Ayesha puts a ruler between them. "Somebody bound this twice."

**Previous choice 2** Zoya finds the faint third impression on her carbon receipt.

The archive smells of damp cardboard. On the wall a notice warns against removing staples. Zain counts two holes in the first page and four in the second. Ayesha puts a ruler between them. "Somebody bound this twice."

**Question** A receipt promises three pages. The cabinet holds two. Check whether a summary replaced the original.

1. **Deposit stub** K14 original, three pages. Witness annex included. Classroom fingerprint 8E21.
2. **Cabinet copy** K14 file C, two pages. No annex. Fingerprint 020A.
3. **Fax record** A two-page summary was routinely faxed. It was marked SUMMARY.
4. **Audit ledger** File C was relabelled ORIGINAL at 16:40, after checkout. Its index still promises three pages.
5. **Recovery set** Set A, three pages, 8E21. Set B, two pages, 020A. Short fingerprints are puzzle values.
6. **Staples** The staple holes are consistent with rebinding. They cannot establish who moved a page.

### Archivist clerk · Archive desk

**Zain** Why is the witness page missing from file C?

**Archivist clerk** It is just the fax.

**Show Audit ledger** → A fax should never occupy the original slot.

<details>
<summary>Five other reactions</summary>

- **Deposit stub** We received three. A shorter version went by fax later.
- **Cabinet copy** That's the length I'd expect for a fax. What does the index call it?
- **Fax record** Yes, we sent that summary every Friday. It had its own label.
- **Recovery set** Those are recovery sets. How was the cabinet copy filed?
- **Staples** I rebind loose files all the time. Check the last change to the index.

</details>

### Ayesha · Investigator

**Zain** Ayesha, what did you sign at intake?

**Ayesha** I remember signing two sheets.

**Show Deposit stub** → I signed the cover and a promise to keep the annex separate. Someone joined those facts.

<details>
<summary>Five other reactions</summary>

- **Cabinet copy** I remember those two pages. Is there an earlier record of what arrived?
- **Fax record** The fax went out after intake. I signed something before that.
- **Audit ledger** I wasn't there at 16:40. Look for the slip we got on arrival.
- **Recovery set** Which of those matched what was deposited? I can't tell from memory.
- **Staples** We used a second staple for a cover sometimes. I need to see the receipt.

</details>

### Analysis and decision

Which recovery set matches the intake fingerprint and length, A or B? **A** · Only A has three pages and the reference value 8E21.

Hints

- Separate a legitimate summary from a change in its classification.
- Match both the number of pages and the intake fingerprint.

**Ayesha** Separate a legitimate summary from a change in its classification.

1. A substitute is indexed as the original
1. A fax never existed
1. Zain personally removed a page

**Finding 1** · Deposit stub + Audit ledger

On the reverse of the third page a pencil mark has survived. Z.M. Ayesha takes a step away from the table.

How will Zain handle the recovery set?

1. Request independent resealing and a custody review
2. Take the loose pages home without a receipt

## 15 · Zain's Signature

**Old inquiry  /  Eight months earlier**

**Previous choice 1** A registrar certifies the recovery and records any earlier custody gaps.

Eight months earlier Zain had been trying to get home before his father's last bus. He remembers the engine running outside. He does not remember the words above his signature. Now he reads them out loud.

**Previous choice 2** The registrar will only certify what was on the table before Zain left.

Eight months earlier Zain had been trying to get home before his father's last bus. He remembers the engine running outside. He does not remember the words above his signature. Now he reads them out loud.

**Question** Zain's signature is on the disputed file. What did he promise to check, and what did he miss later?

1. **Gate ledger** Zain left at 16:09. No return was recorded that afternoon.
2. **Signed intake** 16:05. Zain acknowledged receipt of a sealed K14 envelope. Contents unchecked.
3. **Review stamp** 16:40. Supervisor accepted a two-page original under Kamran's review number.
4. **Old report** Zain later wrote 'annex absent, routine'. He never requested the underlying witness order.
5. **Bus ticket** A ticket was bought at 16:12. The passenger is unnamed.
6. **Ink analysis** Signature consistent with Zain's specimen. No indication of a copied signature.

### Zain · Your statement

**Zain** Zain, read your signature back. What did it certify?

**Zain** I must have certified every page.

**Show Signed intake** → I certified a seal. Later I wrote a conclusion I had no grounds to write.

<details>
<summary>Five other reactions</summary>

- **Gate ledger** I remember running to the gate. I could still have signed before I left.
- **Review stamp** That was Kamran's stamp. I need to see the words above my own name.
- **Old report** I wrote that afterwards. What had I actually agreed to at intake?
- **Bus ticket** My father was waiting at the bus stop. That's why I was rushing.
- **Ink analysis** It's my handwriting. What did I put my name to?

</details>

### Kamran · Inquiry director

**Zain** Kamran, where was I when you approved the file?

**Kamran** You were standing beside me at review.

**Show Gate ledger** → I remember your coat on a chair. Perhaps that is what I saw.

<details>
<summary>Five other reactions</summary>

- **Signed intake** You were there for intake. I thought you stayed for review.
- **Review stamp** That's when I reviewed it. Did anyone record when you went out?
- **Old report** That report came later. I'm trying to remember who was in the room.
- **Bus ticket** There's no name on that ticket. Do you have a gate record?
- **Ink analysis** I never doubted it was your signature. I thought you stayed.

</details>

### Analysis and decision

How many minutes separate the signed intake and supervisor review? **35** · 16:40 minus 16:05 is 35 minutes.

Hints

- Compare the promise signed at intake with what the later report claimed.
- Count from the time on the signed intake to the review stamp.

**Ayesha** Compare the promise signed at intake with what the later report claimed.

1. He approved the payroll batch
1. He certified a death
1. He received a seal and dismissed a missing annex

**Finding 3** · Signed intake + Old report

Zain writes a correction in his own name. There is one line left to fill in. Who had asked to move the witness?

Where should the correction go?

1. Attach it to the independent inquiry
2. Give a copy to Kamran for comment first

## 16 · The Betrayal

**Back stairwell  /  Witness unit**

**Previous choice 1** The inquiry opens a separate review of Zain's earlier work.

Ayesha waits in the stairwell with her shoes in her hand. "I took him out the back. It was the only door without a camera." Upstairs, Kamran calls a press conference and asks for a photograph of Sara.

**Previous choice 2** Kamran returns the correction folded around a witness order.

Ayesha waits in the stairwell with her shoes in her hand. "I took him out the back. It was the only door without a camera." Upstairs, Kamran calls a press conference and asks for a photograph of Sara.

**Question** The missing page was a witness statement. Separate the decision to move Danish from the decision to relabel his file.

1. **Witness order** Ayesha moved Danish to protected accommodation at 16:20. The signed order requires a sealed annex.
2. **Press brief** Kamran requested a single suspect before reviewing the transfer logs.
3. **Annex receipt** Independent clerk received the sealed witness statement at 16:24 under protective order.
4. **Review audio** Kamran says 'Call the short copy the original. The missing page brings our last inquiry back.'
5. **Payroll access** No payment approval appears under the witness order.
6. **Transfer ticket** The van took one passenger to a protected address. Destination redacted.

### Ayesha · Investigator

**Zain** Ayesha, who did you take out the back door?

**Ayesha** I told you everything.

**Show Witness order** → I signed the incomplete summary so nobody could trace him. I should have told you about the seal.

<details>
<summary>Five other reactions</summary>

- **Press brief** He'd already chosen his headline. I wouldn't give him a name.
- **Annex receipt** The clerk saw the envelope. Look for the person who signed the move.
- **Review audio** I heard what Kamran wanted. You need my order to know what I did.
- **Payroll access** There was no payroll authority in my office. We handled people.
- **Transfer ticket** One passenger, yes. The destination stays sealed. You can read the order.

</details>

### Kamran · Inquiry director

**Zain** Kamran, why call a short copy the original?

**Kamran** I was protecting a witness.

**Show Review audio** → I was protecting the last inquiry. Yours as much as mine.

<details>
<summary>Five other reactions</summary>

- **Witness order** That order is in her name. I'm telling you why I agreed.
- **Press brief** I asked for a briefing. Have you heard the private review?
- **Annex receipt** The clerk kept the statement safe. That's what I wanted.
- **Payroll access** No payment crossed my desk that day. You're asking about a file label.
- **Transfer ticket** They kept the destination secret. I thought the paperwork should be just as quiet.

</details>

### Analysis and decision

How many minutes after the move was the annex logged? **4** · The move is logged at 16:20 and receipt at 16:24.

Hints

- Compare the order with Kamran's own words. Their reasons were different.
- Compare the protected move with the clerk's receipt for the sealed statement.

**Ayesha** Compare the order with Kamran's own words. Their reasons were different.

1. Ayesha ordered the wage sweep
1. Ayesha protected a witness and Kamran concealed the omission
1. Kamran authored M19

**Finding 2** · Witness order + Review audio

Kamran turns off the microphone. Through the stairwell door a reporter asks whether Sara has confessed. Ayesha holds out a phone with one number on it.

How should Zain approach the witness?

1. Use the protected line and redact the address
2. Send the unredacted order to the shared desk

# Act V · The Black Ledger

## 17 · The Hidden Witness

**Screened call  /  Safe location**

**Previous choice 1** Ayesha waits beside Zain until the protected line connects.

A man in a laundrette folds a shirt three times on a video feed. He holds a newspaper up to the lens. Zain asks him to stop. "Anyone can hold a paper. Tell me what you saw at reception."

**Previous choice 2** The witness moves again. An independent officer offers a screened interview.

A man in a laundrette folds a shirt three times on a video feed. He holds a newspaper up to the lens. Zain asks him to stop. "Anyone can hold a paper. Tell me what you saw at reception."

**Question** A protected man says he is Danish. Verify his identity separately from the overnight login.

1. **Identity check** An independent officer verified Danish Malik in person against civil records this morning.
2. **Terminal log** 02:37. NX-0047 opened a session on R7. No biometric or individual check.
3. **Laundrette receipt** The receipt records a machine number and no customer name.
4. **Interview** Danish saw a finance runner leave envelope 61 with dispatch at 01:23, as he watched the reception feed. He left the building before midnight.
5. **Clerk statement** Three employees could use R7 during the authentication window.
6. **Family card** A kite drawn on a birthday card. Inside, 'Little Kite, I am sorry I let you think it.'

### Danish · Protected witness

**Zain** Danish, how can we tie you to the 02:37 login?

**Danish** I hoped the login would be enough to prove I was alive.

**Show Terminal log** → I wanted Sara to know I was alive. I cannot tell her who used that desk.

<details>
<summary>Five other reactions</summary>

- **Identity check** He checked me this morning. I wanted you to have proof from that night too.
- **Laundrette receipt** That's where I washed my shirt. There's no name on a washing machine.
- **Interview** I saw the feed from outside. I could still see reception after I left.
- **Clerk statement** Three of us knew that desk. What checks did it make when the account opened?
- **Family card** Little Kite was my name for Sara. I should have written sooner.

</details>

### Officer · Verifying officer

**Zain** How did you establish who was on the call?

**Officer** We had him hold up a newspaper so you could identify him.

**Show Identity check** → That was for the video. I checked his identity before the call.

<details>
<summary>Five other reactions</summary>

- **Terminal log** Someone can use an account without being its owner. I had to identify a face.
- **Laundrette receipt** The receipt puts a machine in a shop. That's about all.
- **Interview** I took his statement after the check. You want the form I signed first.
- **Clerk statement** That's an access list. I was asked to verify one man this morning.
- **Family card** A nickname might convince a sister. I needed a civil record.

</details>

### Analysis and decision

How many people had access to R7 in the stated window? **3** · The clerk lists three possible users. That does not select one.

Hints

- Use the independent identity check for survival. Use the terminal log for its limits.
- Count the employees with access in the clerk's statement. No names are needed.

**Ayesha** Use the independent identity check for survival. Use the terminal log for its limits.

1. Danish survived, but the R7 operator is unresolved
1. Danish sent the threat
1. Danish died eight months ago

**Finding 1** · Identity check + Terminal log

Danish asks Zain to play the end of the recorder backup. "You will hear a clock chime twice. Wait for the second one."

Which channel should the audio team isolate first?

1. The boardroom microphone
2. The corridor intercom

## 18 · The Final Recording

**Boardroom  /  Recorder master**

**Previous choice 1** The boardroom track catches a chair scraping back.

The first chime is followed by nine seconds of silence. Then someone says, "Have the girl copy it where the camera sees her." Zain reaches for pause. Ayesha catches his wrist. The second chime sounds.

**Previous choice 2** The intercom catches a familiar two-note chime.

The first chime is followed by nine seconds of silence. Then someone says, "Have the girl copy it where the camera sees her." Zain reaches for pause. Ayesha catches his wrist. The second chime sounds.

**Question** Danish saw an envelope reach dispatch. Who ordered both the threat and the removal of the backup?

1. **Boardroom audio** 01:16. Speaker directs dispatch to send template 61 as Danish and remove the recorder while Sara copies.
2. **Seating plan** Faris Siddiqui chaired the meeting. Three other people were present.
3. **Clock sample** First chime at 01:16:10. Second chime at 01:16:29. Both are on the continuous master.
4. **Signed minutes** Faris individually acknowledges his instruction to send the threat under Danish's label and collect the backup. Independent secretary countersigned.
5. **Envelope scan** Template 61 printed at 01:19. Its folded edge matches Bilal's retained carbon.
6. **Intercom** The chime is shared by all boardrooms. It cannot identify a speaker.

### Secretary · Minute taker

**Zain** What did the chair tell dispatch to do?

**Secretary** We only discussed a fire drill.

**Show Signed minutes** → He called it a drill when I objected. I wrote the instruction down word for word.

<details>
<summary>Five other reactions</summary>

- **Boardroom audio** You can hear the words. I wrote down who took responsibility for them.
- **Seating plan** Four of us heard it. Only one signed for the instruction.
- **Clock sample** Those times tell me where to play the tape. Did you find the signed page?
- **Envelope scan** That print came after the meeting. My minutes came first.
- **Intercom** We hear that chime in every room. It isn't the part that kept me awake.

</details>

### Faris · Board chair

**Zain** Faris, what was said between the two chimes?

**Faris** You cannot identify me by a bell.

**Show Boardroom audio** → I know what comes next. Did the secretary give you the minutes?

<details>
<summary>Five other reactions</summary>

- **Seating plan** I chaired it. Other people spoke too. Play me the actual instruction.
- **Clock sample** Nineteen seconds could hold any number of things. What do you hear?
- **Signed minutes** You have my signature. I want to hear what the recorder picked up.
- **Envelope scan** I never touched the envelope. Do you have a recording of the meeting?
- **Intercom** Exactly. Anyone upstairs could have heard that sound.

</details>

### Analysis and decision

How many seconds separate the two chimes? **19** · Both fall in the same minute, 29 minus 10.

Hints

- A seat and a voice are weak evidence alone. Find the explicit acknowledgment.
- Both chimes are in the same minute. Subtract the seconds on the clock sample.

**Ayesha** A seat and a voice are weak evidence alone. Find the explicit acknowledgment.

1. Bilal's
1. Sara's
1. Faris's

**Finding 3** · Boardroom audio + Signed minutes

The secretary slides over two postcards. Both are signed The Archivist. The handwriting changes halfway through a sentence.

Who should examine the cards?

1. Invite both depositors separately
2. Ask the archive to release its countersigns

## 19 · The Archivist

**Archive desk  /  Signed deposits**

**Previous choice 1** Two witnesses describe a shared name without hearing each other.

One card says "I count the names." The other says "I count the days." Laid together, their torn edges make a ledger line. Zain sees how easy it was to believe a single person had written everything.

**Previous choice 2** The archive releases a pair of independently witnessed declarations.

One card says "I count the names." The other says "I count the days." Laid together, their torn edges make a ledger line. Zain sees how easy it was to believe a single person had written everything.

**Question** Faris used Danish's name as cover. Check whether the archive name also hides more than one person.

1. **First declaration** Danish identifies his signed deposits as odd entries under the name Archivist. Clerk witnessed the declaration.
2. **Threat label** M19 displayed Danish. The boardroom order directed dispatch to borrow his name.
3. **Second declaration** Zoya identifies her signed deposits as even entries under Archivist. A different clerk witnessed the declaration.
4. **Deposit series** Entries 01 through 08 inclusive. Odd and even entries alternate without gaps.
5. **Runner receipt** Bilal accepted an envelope and relayed the text. No share of S14 appears in his records.
6. **Box K14** A handwritten index reads 'Names to Danish. Dates to Zoya. Give both halves to the workers.'

### Zoya · Payroll analyst

**Zain** Zoya, what did you do under the name Archivist?

**Zoya** I was only keeping spare copies.

**Show Second declaration** → Even days were mine. If he missed one, I was supposed to take the ledger outside.

<details>
<summary>Five other reactions</summary>

- **First declaration** Danish took the odd ones. You should ask me about my own statement.
- **Threat label** I saw the name they borrowed for the threat. We used a different one for the ledger.
- **Deposit series** Eight entries, two sets of dates. Did you find who signed the even ones?
- **Runner receipt** Bilal carried the words. We were trying to preserve the records.
- **Box K14** I kept dates. I can show you which deposits I signed for.

</details>

### Danish · Protected witness

**Zain** Danish, which entries did you personally sign?

**Danish** I had to write everything myself.

**Show First declaration** → Only the odd pages. I wanted to keep her out of your report.

<details>
<summary>Five other reactions</summary>

- **Threat label** They used my name on the phone. Check how I signed the deposits.
- **Second declaration** She's made her statement? Then you should read mine beside it.
- **Deposit series** Eight entries in all. My declaration lists which ones I took.
- **Runner receipt** He sent the threat. He never brought me a ledger.
- **Box K14** That was our arrangement. Look for my signature on the first declaration.

</details>

### Analysis and decision

How many of entries 01 through 08 belong to Zoya? **4** · 02, 04, 06 and 08 are even.

Hints

- Separate the borrowed family name from the two people signing the ledger.
- Count even entry numbers in the deposit series, including the last entry.

**Ayesha** Separate the borrowed family name from the two people signing the ledger.

1. Faris alone
1. Danish and Zoya
1. Bilal and Sara

**Finding 2** · First declaration + Second declaration

A draft charge arrives from upstairs. It ends at the relay desk. Bilal has already taken the laces out of his shoes.

Which recommendation should accompany the findings?

1. Trace the order past Bilal to its beneficiary
2. Recommend charging only the messenger

## 20 · What Remains

**Final hearing  /  Bank return**

**Previous choice 1** The prosecutor requests the settlement register before signing.

At sunrise Sara arrives with seventeen envelopes. Each contains a payslip and a blank line for an address. "If you find the money," she says, "please don't send it back to the office." Zain opens the last sealed register.

**Previous choice 2** A single-name charge goes into the morning bundle. Bilal calls his mother.

At sunrise Sara arrives with seventeen envelopes. Each contains a payslip and a blank line for an address. "If you find the money," she says, "please don't send it back to the office." Zain opens the last sealed register.

**Question** The archive is complete. Follow the wages past Kite Facilities to the final recipient before you release the report.

1. **Settlement receipt** The three wage samples reached Kite Facilities account S14. S14 sent the full 10000 to account P9.
2. **Camera and draft** 02:32 pasted reply. 02:33 corrected desk frame. 02:34 transfer completed. Sara operated PC-04 under threat.
3. **Courier record** BK-0904 was collected separately. It held the audit backup. VX-8821 was the visible copy.
4. **Beneficial ownership** Certified register and bank return identify Faris Siddiqui as sole owner of P9 and controller of Kite Facilities.
5. **Order timeline** 01:19 print. 01:38 relay. 02:37 shared login. The last event has no verified operator.
6. **Workers' roll** Seventeen workers authorize a redacted release of both archive halves. On the reverse are seventeen forwarding addresses.

### Sara · Worker liaison

**Zain** Sara, who should receive the recovered wages?

**Sara** I nearly sent the money back through payroll. Can you show me where it went?

**Show Settlement receipt** → So the company sent it straight on to P9. Use the workers' addresses on the back.

<details>
<summary>Five other reactions</summary>

- **Camera and draft** Yes, that's me at the desk. What I need now is the trail of the wages.
- **Courier record** The other parcel held the audit. Did it tell you where the money went?
- **Beneficial ownership** He owns that account? Show me how the wages got there.
- **Order timeline** I still wake up at that hour. I'd rather talk about the workers now.
- **Workers' roll** They gave me those addresses. I told them the company could handle repayment.

</details>

### Faris · Board chair

**Zain** Faris, who controls the account at the end of the trail?

**Faris** I have never owned that account.

**Show Beneficial ownership** → It was supposed to close before the audit. Who kept the return?

<details>
<summary>Five other reactions</summary>

- **Settlement receipt** P9 is a number. Did the bank put a name beside it?
- **Camera and draft** Sara was at the computer. We're talking about ownership now.
- **Courier record** The courier carried a drive. Did he carry a bank mandate too?
- **Order timeline** You have a list of times. Where is the ownership register?
- **Workers' roll** Those are the workers' addresses. Show me a certified return with my name.

</details>

### Analysis and decision

How many minutes passed from the threat being sent to transfer completion? **56** · From 01:38 to 02:00 is 22 minutes. Another 34 makes 56.

Hints

- Follow the money one transaction beyond the supplier. The login is a different question.
- Time from the relay threat to the completed copy crosses 02:00. Ignore the later login.

**Ayesha** Follow the money one transaction beyond the supplier. The login is a different question.

1. Faris Siddiqui
1. Bilal
1. Sara Malik

**Finding 1** · Settlement receipt + Beneficial ownership

Zain puts the payment trail beside the signed order. He leaves one field empty, the name behind the 02:37 login. Ayesha reads it twice. "Good. We can live with a blank."

What should Zain do with the case?

1. Submit the findings and recommendation with a redacted copy
2. Seal the inquiry pending identification of the R7 user

## Endings in priority order

D 1 means the first decision on a chapter’s closing screen. D 2 means the second.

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
