// Included by Story.hpp inside namespace ledger.
inline Chapter later(int chapter, int choices)
{
    switch (chapter)
    {
    case 4:
        return {
            "The Dead Man's Phone",
            "\"You found my account. Now find out who declared me dead.\" The call ends before Zain can "
            "ask the caller his name. At the exchange, a repairman is winding red thread around a "
            "cracked receiver. Sara says Danish did that to all his things. The repairman says half the "
            "city does it.",
            "Which channel carried M19?",
            {{{"Call receipt", "The incoming call used a public extension. No speaker verification."},
              {"Carrier slip", "Danish's SIM was retired on 12 April. Service never resumed."},
              {"Contact cache",
               "The display label DANISH is stored on Sara's phone against several endpoints."},
              {"Relay ledger", "M19 originated on company desk R7. The relay copied the contact label "
                               "into the message."},
              {"Relay clock", "The clock reads 01:44 for M19. It runs six minutes fast."},
              {"Repair ticket", "Red thread supplied in bulk to the entire exchange."}}},
            {{{"Sara", "I knew it was him when I saw the name.", 3,
               "I saved the help desk under his name so I could reach him on shift. I forgot about "
               "that."},
              {"Operator", "It came from his SIM.", 2,
               "I was reading the subscriber field. The number was retired. Check our company "
               "gateway."}}},
            "What was the master time for M19 in HH:MM?",
            "01:38",
            "Subtract six minutes from the relay reading.",
            {"I checked the carrier history. The old name survived longer than the service.",
             "Compare records 2 and 4. Challenge Sara with record 3.",
             "Puzzle answer 01:38. File F 2 2 4."},
            {"Danish's active SIM", "The company relay", "A verified personal call"},
            2,
            2,
            4,
            "Zain writes R7 on the repair ticket. Underneath, he finds the pressure marks of a duty "
            "swap.",
            "Who should hear the recording first?",
            "Play it privately for Sara",
            "Send a transcript to the shift office",
            "I checked the carrier history. The old name survived longer than the service."};
    case 5:
        return {"A Borrowed Voice",
                string((choices & (1 << 4)) ? "Sara remembers a squeaking chair behind the caller."
                                            : "The office recognizes the relay's two-note chime.") +
                    "\n\n" +
                    "The reception chair squeals when Zain sits down. A duty card still says Hamza. On "
                    "the security monitor Bilal is taking a cup of tea from someone just outside the "
                    "picture. Zain rewinds until the steam runs back into the cup.",
                "Distinguish the messenger from the author.",
                {{{"Duty card", "Hamza assigned to R7 until 02:00. Relief notes are on the reverse."},
                  {"Reception camera",
                   "01:38 master. Bilal alone at R7 presses Send on a window marked M19."},
                  {"Lift ticket", "Hamza made a recorded plant-room call from 01:35 to 01:43."},
                  {"Carbon copy", "Order 61 contains the exact threat and a scripted reply. Printed at "
                                  "01:19, before the relief shift began."},
                  {"Desk audit", "M19 sent locally at 01:38. No remote session."},
                  {"Tea receipt",
                   "Two cups delivered by Naila. The second was paid for by the director's office."}}},
                {{{"Bilal", "I didn't write those words.", 2,
                   "I pressed send. Naila brought a sealed envelope and said it was a drill. I knew "
                   "better."},
                  {"Naila", "The dispatch order came after the message.", 4,
                   "I remember the envelope now. The printer had already folded it shut."}}},
                "How many minutes separated printing and sending?",
                "19",
                "01:38 minus 01:19 is nineteen minutes.",
                {"The hand on the keyboard and the voice giving orders can belong to different people.",
                 "Compare records 2 and 4. Challenge Bilal with record 2.",
                 "Puzzle answer 19. File F 3 2 4."},
                {"Hamza sent it", "Bilal invented the wording", "Bilal sent prepared wording"},
                3,
                2,
                4,
                "Bilal pulls the duty card from its sleeve. On the back a courier has drawn two "
                "rectangles. Only one has a tick.",
                "How should Zain record Bilal's cooperation?",
                "Use a protected witness code",
                "Use his name in the dispatch inquiry",
                "The hand on the keyboard and the voice giving orders can belong to different people."};
    case 6:
        return {
            "The Second USB",
            string((choices & (1 << 5)) ? "Bilal volunteers the courier's locker number."
                                        : "Naila releases a duplicate dispatch manifest.") +
                "\n\n" +
                "A baggage carousel turns in the basement of Meridian House. There is no luggage on it. "
                "A grey tray makes the same journey every thirty seconds. On its third pass Zain "
                "notices a strip of tape precisely the width of a thumb drive.",
            "Identify the second parcel by custody and reference.",
            {{{"Tray label", "Parcel 61-B. Recorder room. The courier signed for it at 02:36."},
              {"Client receipt", "VX-8821 received 842 MB on PC-04 at 02:34."},
              {"Full register", "Parcel 61-B contains BK-0904. The other line assigns VX-8821 to Sara."},
              {"Intake table",
               "A = VX-8821 / 71B0. B = BK-0904 / 4AF9. Classroom digest suffixes only."},
              {"Recorder reference",
               "The independent recorder's signed digest ends 4AF9. Match this against the intake table."},
              {"Dispatch note", "The handover point is chair 17 in the employee waiting room."}}},
            {{{"Courier", "Both packages came from finance.", 1,
               "The second was already sealed when I got to the recorder room."},
              {"Hamza", "The cropped register only showed one device.", 3,
               "The missing line is our independent recorder backup. It runs even when the desktop is "
               "off."}}},
            "Which intake item matches the signed reference, A or B?",
            "B",
            "The supplied reference and item B both end in 4AF9.",
            {"Match the parcel number first. Then compare the supplied fingerprints.",
             "Compare records 3 and 5. Challenge Courier with record 1.",
             "Puzzle answer B. File F 1 3 5."},
            {"BK-0904 carried the recorder backup", "Both drives came from PC-04",
             "VX-8821 held the backup"},
            1,
            3,
            5,
            "Ayesha finds a voice memo indexed to chair 17. The woman on it says, \"They only pay me "
            "when I don't come to work.\"",
            "How will the recorder travel?",
            "Seal the original and examine a copy",
            "Borrow the unsealed original for a quick review",
            "Match the parcel number first. Then compare the supplied fingerprints."};
    case 7:
        return {"Empty Chair",
                string((choices & (1 << 6)) ? "An independent seal preserves the recorder's history."
                                            : "The courier refuses to certify the gap in custody.") +
                    "\n\n" +
                    "Chair 17 has a cardigan draped over its back. A paper cup beside it is still warm. "
                    "The receptionist says the woman left in an ambulance. There is no ambulance on the "
                    "street camera. Zain finds a child's drawing under the cup.",
                "What is the last supported destination?",
                {{{"Visitor book",
                   "Visitor M-17 arrived at 05:10. A receptionist added 'hospital' later in blue ink."},
                  {"Exit camera",
                   "05:26. A woman matching the visitor walks unassisted into the staff lift."},
                  {"Lift history",
                   "05:26 staff lift goes directly from reception to payroll floor 6. No other stop."},
                  {"Street camera",
                   "No ambulance entered the forecourt. The rear door is outside the frame."},
                  {"Drawing", "Seventeen little windows and a kite. Initials M.A. on the reverse."},
                  {"Clinic desk",
                   "No admission under the visitor's name. Unregistered patients remain possible."}}},
                {{{"Receptionist", "She couldn't walk.", 2,
                   "She asked me to say that. She was afraid of the man waiting by the front door."},
                  {"Porter", "The lift stopped in the car park.", 3,
                   "I was looking at yesterday's maintenance screen."}}},
                "How many minutes passed between arrival and the lift trip?",
                "16",
                "The visitor book reads 05:10 and the camera reads 05:26.",
                {"The lift log covers the whole trip. The street camera covers only one entrance.",
                 "Compare records 2 and 3. Challenge Receptionist with record 2.",
                 "Puzzle answer 16. File F 2 2 3."},
                {"Hospital", "Payroll floor", "An unknown ambulance"},
                2,
                2,
                3,
                "In the lift mirror someone has written 0047 in soap. The doors open on a floor of "
                "empty desks. Every attendance light is green.",
                "Who searches payroll with Zain?",
                "Invite Ayesha to examine the originals",
                "Request a supervisor's inventory",
                "The lift log covers the whole trip. The street camera covers only one entrance."};
    case 8:
        return {
            "Employee 47",
            string((choices & (1 << 7)) ? "Ayesha recognizes the old payroll template."
                                        : "A supervisor supplies an inventory signed at dawn.") +
                "\n\n" +
                "The payroll clerk brings Danish's personnel jacket in a kitchen freezer bag. A pipe "
                "burst last winter, she says. The certificate at the front is perfectly dry. The sheet "
                "behind it has a tide mark through the date.",
            "What continued after the status change?",
            {{{"Personnel jacket",
               "An internal amendment marks NX-0047 deceased. No certificate number."},
              {"Batch log", "Job B17 replaced seventeen active statuses with deceased at 23:10."},
              {"Civil reply", "No matching registration found in the supplied district search. Other "
                              "districts were not checked."},
              {"Payroll run", "NX-0047 remained payable after B17. Twelve transfers cleared."},
              {"Approval slip", "The department stamp was applied to an entire stack at once."},
              {"Margin note", "Mariam Ali, visitor M-17, wrote 'Ask where the change goes' beside the "
                              "first transfer."}}},
            {{{"Clerk", "We stopped payment as soon as the flag changed.", 4,
               "Those were supposed to be reversals. They cleared as wages."},
              {"Kamran", "One typo is all we have.", 2,
               "Seventeen? Send me the list before you show anyone else."}}},
            "How many accounts besides Danish's changed in B17?",
            "16",
            "One of the seventeen is NX-0047.",
            {"The civil search was limited. The pay history is stronger evidence of a process failure.",
             "Compare records 1 and 4. Challenge Clerk with record 4.",
             "Puzzle answer 16. File F 1 1 4."},
            {"Payments to a flagged employee record", "Verified death benefits", "Attendance in person"},
            1,
            1,
            4,
            "Zoya gives Zain three slips she has kept in her purse. She has carried them for eight "
            "months.",
            "Which trail should be copied first?",
            "Copy the batch history",
            "Copy the payment approvals",
            "The civil search was limited. The pay history is stronger evidence of a process failure."};
    case 9:
        return {
            "Ghost Payroll",
            string((choices & (1 << 8)) ? "The batch history reveals a nightly sweep."
                                        : "The approvals show the same counterparty code.") +
                "\n\n" +
                "Zoya places three bus tickets on the desk. \"Pretend these are bank accounts.\" She "
                "moves coins between them until every ticket is empty. Then she opens her other hand. "
                "All the coins are there.",
            "Where did the sampled wages end up?",
            {{{"Payment extract", "Three sample accounts receive 4000, 3500 and 2500 rupees."},
              {"Sweep log",
               "At midnight all three balances move to settlement ID S14. No employee withdrawal."},
              {"Expense memo", "A proposed bank fee of 100 rupees was rejected before processing."},
              {"Settlement directory",
               "S14 belongs to Kite Facilities, a supplier. It is not an employee account."},
              {"Personal account", "No individual beneficiary is listed in this settlement extract."},
              {"Snapshot index",
               "Two copies of the payroll ledger were stored under the label Archivist."}}},
            {{{"Zoya", "We were supposed to pay individuals.", 2,
               "At midnight their pay went to a supplier. I started keeping snapshots."},
              {"Accountant", "The difference is a service fee.", 3,
               "Then somebody used a rejected proposal as cover."}}},
            "How many rupees reached S14 from the three samples? Use digits.",
            "10000",
            "All three payments were swept. The rejected fee did not apply.",
            {"Separate the account owner from the person who ultimately controls it.",
             "Compare records 2 and 4. Challenge Zoya with record 2.",
             "Puzzle answer 10000. File F 3 2 4."},
            {"With the clerk personally", "In three cash withdrawals",
             "In a supplier settlement account"},
            3,
            2,
            4,
            "Every supplier address points to a different office. The postman laughs when he sees the "
            "list. \"They all fit in the same letterbox.\"",
            "How should the address check proceed?",
            "Use the public tenancy register",
            "Meet the caretaker in person",
            "Separate the account owner from the person who ultimately controls it."};
    case 10:
        return {
            "Seventeen Empty Offices",
            string((choices & (1 << 9)) ? "The register lists one collection box."
                                        : "The caretaker hands over a common mail key receipt.") +
                "\n\n" +
                "The brass plates at Meridian House run from 101 through 117. Behind each door there is "
                "only a shallow cupboard. The caretaker has been paid for years to dust the plates "
                "every Tuesday.",
            "What can the address evidence establish?",
            {{{"Tenancy register",
               "Units 101 through 117 inclusive are correspondence addresses with no occupied rooms."},
              {"Electricity record", "The entire corridor shares one lighting circuit."},
              {"Collection sheet",
               "All seventeen unit numbers use box K14, collected under one authorization."},
              {"Business cards",
               "Seventeen different trading names. Three use an identical fax number."},
              {"Authority letter",
               "Kite Facilities acts as mail agent. Agency alone does not establish ownership."},
              {"Lost property", "An old team photograph was tucked into the K14 envelope."}}},
            {{{"Caretaker", "There are seventeen full offices upstairs.", 1,
               "They pay for addresses. The desks in the brochure were rented for a day."},
              {"Postman", "Different people pick up each letter.", 3,
               "Separate envelopes, yes. I put them all in the same locked box."}}},
            "How many numbered units are in the inclusive range?",
            "17",
            "117 minus 101 plus one includes both endpoints.",
            {"Common mail handling is a lead. Ownership requires separate evidence.",
             "Compare records 1 and 3. Challenge Caretaker with record 1.",
             "Puzzle answer 17. File F 2 1 3."},
            {"All tenants are criminals", "The addresses share a collection point",
             "The same person owns every firm"},
            2,
            1,
            3,
            "In the photograph Danish stands beside a woman with her face cut away. A reflection in the "
            "window still shows her badge.",
            "Where should Zain take the photograph?",
            "Scan it under witness supervision",
            "Ask the photographer for a duplicate",
            "Common mail handling is a lead. Ownership requires separate evidence."};
    case 11:
        return {
            "The Photograph",
            string((choices & (1 << 10)) ? "The witnessed scan retains the window reflection."
                                         : "The photographer sends the original contact sheet.") +
                "\n\n" +
                "Ayesha holds the print against the light. \"Look at the window, not the hole.\" A "
                "badge hangs backwards in the reflection. Zain recognizes the habit of wearing it "
                "inside out. Zoya did that whenever she crossed the factory floor.",
            "Who shared the deposit with Danish?",
            {{{"Photo inventory", "The print is dated before Danish disappeared. Its date cannot "
                                  "establish later survival."},
              {"Window enlargement",
               "Reflected badge digits read 620. The image is horizontally mirrored."},
              {"Staff register", "Badge 026 was assigned to Zoya. Badge 620 belonged to a contractor."},
              {"Archive receipt",
               "Danish and the holder of badge 026 jointly deposited payroll snapshots in box K14."},
              {"Press clipping", "The factory opened two years before the employment amendment."},
              {"Contact sheet", "A chalkboard behind the team reads 'Two copies. Two hands.'"}}},
            {{{"Zoya", "I hardly knew Danish.", 4,
               "We took turns keeping the ledger. He worried that a single copy could be changed."},
              {"Ayesha", "I thought the badge belonged to a contractor.", 2,
               "I forgot the window reversed it. Check the leading zero."}}},
            "Read the badge in its original direction. Keep all three digits.",
            "026",
            "The mirror reverses 620 to 026.",
            {"Resolve the badge against the directory before trusting a familiar face.",
             "Compare records 3 and 4. Challenge Zoya with record 4.",
             "Puzzle answer 026. File F 1 3 4."},
            {"Zoya", "The contractor", "The photographer"},
            1,
            3,
            4,
            "Zoya asks to see the last page of Zain's old report. \"You signed for our envelope. Why is "
            "the page count different now?\"",
            "Where should Zain keep the scan?",
            "Give a sealed duplicate to Zoya",
            "Keep the only working copy in the bureau",
            "Resolve the badge against the directory before trusting a familiar face."};
    case 12:
        return {
            "Someone Is Watching",
            string((choices & (1 << 11)) ? "Zoya agrees to compare her duplicate later."
                                         : "The bureau logs a single copy in its own cabinet.") +
                "\n\n" +
                "Zain's desk phone rings. A man's voice reads the last sentence of a note Zain has just "
                "typed. Across the room the blinds are closed. Ayesha turns his monitor towards the "
                "wall. The caller keeps reading.",
            "Where could someone have read the note remotely?",
            {{{"Phone log", "Extension 12 received a call at 10:18. Caller ID withheld."},
              {"Print queue", "10:14. A live transcript of desk 12 went to review channel Q8. The line "
                              "about the envelope is present."},
              {"Window camera", "The blinds remained closed from 10:00 until noon."},
              {"Channel directory",
               "Q8 is the internal review room. Its printer serves multiple supervisors."},
              {"Service order",
               "Automatic review copies were enabled at 09:57. The order bears a departmental stamp."},
              {"Wastebasket", "A torn receipt reads 'K14 / three pages'. The case file contains two."}}},
            {{{"Technician", "Nobody printed your note.", 2,
               "I only checked the local tray. A copy went upstairs."},
              {"Kamran", "That room is mine alone.", 4,
               "Three deputies have keys. I wanted you to stop asking them questions."}}},
            "How many minutes before the call did the transcript enter the queue?",
            "4",
            "The queue received the note at 10:14 and the call came at 10:18.",
            {"Trace the output channel before naming the caller.",
             "Compare records 2 and 4. Challenge Technician with record 2.",
             "Puzzle answer 4. File F 2 2 4."},
            {"The street", "The review room", "Only on Zain's monitor"},
            2,
            2,
            4,
            "In the warm tray upstairs lies a page headed K14. The first line is in Zain's handwriting. "
            "The last line is missing.",
            "Who should verify the page count?",
            "Ask the archive registrar",
            "Ask Zoya to check the deposit stub",
            "Trace the output channel before naming the caller."};
    case 13:
        return {"Altered Evidence",
                string((choices & (1 << 12))
                           ? "The registrar breaks a wax seal in front of two witnesses."
                           : "Zoya finds the faint third impression on her carbon receipt.") +
                    "\n\n" +
                    "The archive smells of damp cardboard. On the wall a notice warns against removing "
                    "staples. Zain counts two holes in the first page and four in the second. Ayesha "
                    "puts a ruler between them. \"Somebody bound this twice.\"",
                "What defect is documented in file C?",
                {{{"Deposit stub",
                   "K14 original, three pages. Witness annex included. Classroom fingerprint 8E21."},
                  {"Cabinet copy", "K14 file C, two pages. No annex. Fingerprint 020A."},
                  {"Fax record", "A two-page summary was routinely faxed. It was marked SUMMARY."},
                  {"Audit ledger", "File C was relabelled ORIGINAL at 16:40, after checkout. Its index "
                                   "still promises three pages."},
                  {"Recovery set", "Set A, three pages, 8E21. Set B, two pages, 020A. Short "
                                   "fingerprints are puzzle values."},
                  {"Staples", "The staple holes are consistent with rebinding. They cannot establish "
                              "who moved a page."}}},
                {{{"Archivist clerk", "It is just the fax.", 4,
                   "A fax should never occupy the original slot."},
                  {"Ayesha", "I remember signing two sheets.", 1,
                   "I signed the cover and a promise to keep the annex separate. Someone joined those "
                   "facts."}}},
                "Which recovery set matches the intake fingerprint and length, A or B?",
                "A",
                "Only A has three pages and the reference value 8E21.",
                {"Separate a legitimate summary from a change in its classification.",
                 "Compare records 1 and 4. Challenge Archivist clerk with record 4.",
                 "Puzzle answer A. File F 1 1 4."},
                {"A substitute is indexed as the original", "A fax never existed",
                 "Zain personally removed a page"},
                1,
                1,
                4,
                "On the reverse of the third page a pencil mark has survived. Z.M. Ayesha takes a step "
                "away from the table.",
                "How will Zain handle the recovery set?",
                "Request independent resealing and a custody review",
                "Take the loose pages home without a receipt",
                "Separate a legitimate summary from a change in its classification."};
    case 14:
        return {"Zain's Signature",
                string((choices & (1 << 13))
                           ? "A registrar certifies the recovery and records any earlier custody gaps."
                           : "The registrar will only certify what was on the table before Zain left.") +
                    "\n\n" +
                    "Eight months earlier Zain had been trying to get home before his father's last "
                    "bus. He remembers the engine running outside. He does not remember the words above "
                    "his signature. Now he reads them out loud.",
                "What did Zain actually sign for and later overlook?",
                {{{"Gate ledger", "Zain left at 16:09. No return was recorded that afternoon."},
                  {"Signed intake",
                   "16:05. Zain acknowledged receipt of a sealed K14 envelope. Contents unchecked."},
                  {"Review stamp",
                   "16:40. Supervisor accepted a two-page original under Kamran's review number."},
                  {"Old report", "Zain later wrote 'annex absent, routine'. He never requested the "
                                 "underlying witness order."},
                  {"Bus ticket", "A ticket was bought at 16:12. The passenger is unnamed."},
                  {"Ink analysis",
                   "Signature consistent with Zain's specimen. No indication of a copied signature."}}},
                {{{"Zain", "I must have certified every page.", 2,
                   "I certified a seal. Later I wrote a conclusion I had no grounds to write."},
                  {"Kamran", "You were standing beside me at review.", 1,
                   "I remember your coat on a chair. Perhaps that is what I saw."}}},
                "How many minutes separate the signed intake and supervisor review?",
                "35",
                "16:40 minus 16:05 is 35 minutes.",
                {"Compare the promise signed at intake with what the later report claimed.",
                 "Compare records 2 and 4. Challenge Zain with record 2.",
                 "Puzzle answer 35. File F 3 2 4."},
                {"He approved the payroll batch", "He certified a death",
                 "He received a seal and dismissed a missing annex"},
                3,
                2,
                4,
                "Zain writes a correction in his own name. There is one line left to fill in. Who had "
                "asked to move the witness?",
                "Where should the correction go?",
                "Attach it to the independent inquiry",
                "Give a copy to Kamran for comment first",
                "Compare the promise signed at intake with what the later report claimed."};
    case 15:
        return {
            "The Betrayal",
            string((choices & (1 << 14))
                       ? "The inquiry opens a separate review of Zain's earlier work."
                       : "Kamran returns the correction folded around a witness order.") +
                "\n\n" +
                "Ayesha waits in the stairwell with her shoes in her hand. \"I took him out the back. "
                "It was the only door without a camera.\" Upstairs, Kamran calls a press conference and "
                "asks for a photograph of Sara.",
            "Which actions explain the missing statement and false label?",
            {{{"Witness order", "Ayesha moved Danish to protected accommodation at 16:20. The signed "
                                "order requires a sealed annex."},
              {"Press brief", "Kamran requested a single suspect before reviewing the transfer logs."},
              {"Annex receipt", "Independent clerk received the sealed witness statement at 16:24 under "
                                "protective order."},
              {"Review audio", "Kamran says 'Call the short copy the original. The missing page brings "
                               "our last inquiry back.'"},
              {"Payroll access", "No payment approval appears under the witness order."},
              {"Transfer ticket",
               "The van took one passenger to a protected address. Destination redacted."}}},
            {{{"Ayesha", "I told you everything.", 1,
               "I signed the incomplete summary so nobody could trace him. I should have told you about "
               "the seal."},
              {"Kamran", "I was protecting a witness.", 4,
               "I was protecting the last inquiry. Yours as much as mine."}}},
            "How many minutes after the move was the annex logged?",
            "4",
            "The move is logged at 16:20 and receipt at 16:24.",
            {"Compare the order with Kamran's own words. Their reasons were different.",
             "Compare records 1 and 4. Challenge Ayesha with record 1.",
             "Puzzle answer 4. File F 2 1 4."},
            {"Ayesha ordered the wage sweep",
             "Ayesha protected a witness and Kamran concealed the omission", "Kamran authored M19"},
            2,
            1,
            4,
            "Kamran turns off the microphone. Through the stairwell door a reporter asks whether Sara "
            "has confessed. Ayesha holds out a phone with one number on it.",
            "How should Zain approach the witness?",
            "Use the protected line and redact the address",
            "Send the unredacted order to the shared desk",
            "Compare the order with Kamran's own words. Their reasons were different."};
    case 16:
        return {
            "The Hidden Witness",
            string(
                (choices & (1 << 15))
                    ? "Ayesha waits beside Zain until the protected line connects."
                    : "The witness moves again. An independent officer offers a screened interview.") +
                "\n\n" +
                "A man in a laundrette folds a shirt three times on a video feed. He holds a newspaper "
                "up to the lens. Zain asks him to stop. \"Anyone can hold a paper. Tell me what you saw "
                "at reception.\"",
            "What is now established?",
            {{{"Identity check", "An independent officer verified Danish Malik in person against civil "
                                 "records this morning."},
              {"Terminal log",
               "02:37. NX-0047 opened a session on R7. No biometric or individual check."},
              {"Laundrette receipt", "The receipt records a machine number and no customer name."},
              {"Interview", "Danish saw a finance runner leave envelope 61 with dispatch at 01:23, as "
                            "he watched the reception feed. He left the building before midnight."},
              {"Clerk statement", "Three employees could use R7 during the authentication window."},
              {"Family card", "A kite drawn on a birthday card. Inside, 'Little Kite, I am sorry I let "
                              "you think it.'"}}},
            {{{"Danish", "I hoped the login would be enough to prove I was alive.", 2,
               "I wanted Sara to know I was alive. I cannot tell her who used that desk."},
              {"Officer", "We had him hold up a newspaper so you could identify him.", 1,
               "That was for the video. I checked his identity before the call."}}},
            "How many people had access to R7 in the stated window?",
            "3",
            "The clerk lists three possible users. That does not select one.",
            {"Use the independent identity check for survival. Use the terminal log for its limits.",
             "Compare records 1 and 2. Challenge Danish with record 2.",
             "Puzzle answer 3. File F 1 1 2."},
            {"Danish survived, but the R7 operator is unresolved", "Danish sent the threat",
             "Danish died eight months ago"},
            1,
            1,
            2,
            "Danish asks Zain to play the end of the recorder backup. \"You will hear a clock chime "
            "twice. Wait for the second one.\"",
            "Which channel should the audio team isolate first?",
            "The boardroom microphone",
            "The corridor intercom",
            "Use the independent identity check for survival. Use the terminal log for its limits."};
    case 17:
        return {
            "The Final Recording",
            string((choices & (1 << 16)) ? "The boardroom track catches a chair scraping back."
                                         : "The intercom catches a familiar two-note chime.") +
                "\n\n" +
                "The first chime is followed by nine seconds of silence. Then someone says, \"Have the "
                "girl copy it where the camera sees her.\" Zain reaches for pause. Ayesha catches his "
                "wrist. The second chime sounds.",
            "Whose instruction paired a visible copy with removal of the backup?",
            {{{"Boardroom audio", "01:16. Speaker directs dispatch to send template 61 as Danish and "
                                  "remove the recorder while Sara copies."},
              {"Seating plan", "Faris Siddiqui chaired the meeting. Three other people were present."},
              {"Clock sample",
               "First chime at 01:16:10. Second chime at 01:16:29. Both are on the continuous master."},
              {"Signed minutes",
               "Faris individually acknowledges his instruction to send the threat under Danish's label "
               "and collect the backup. Independent secretary countersigned."},
              {"Envelope scan",
               "Template 61 printed at 01:19. Its folded edge matches Bilal's retained carbon."},
              {"Intercom", "The chime is shared by all boardrooms. It cannot identify a speaker."}}},
            {{{"Secretary", "We only discussed a fire drill.", 4,
               "He called it a drill when I objected. I wrote the instruction down word for word."},
              {"Faris", "You cannot identify me by a bell.", 1,
               "I know what comes next. Did the secretary give you the minutes?"}}},
            "How many seconds separate the two chimes?",
            "19",
            "Both fall in the same minute, 29 minus 10.",
            {"A seat and a voice are weak evidence alone. Find the explicit acknowledgment.",
             "Compare records 1 and 4. Challenge Secretary with record 4.",
             "Puzzle answer 19. File F 3 1 4."},
            {"Bilal's", "Sara's", "Faris's"},
            3,
            1,
            4,
            "The secretary slides over two postcards. Both are signed The Archivist. The handwriting "
            "changes halfway through a sentence.",
            "Who should examine the cards?",
            "Invite both depositors separately",
            "Ask the archive to release its countersigns",
            "A seat and a voice are weak evidence alone. Find the explicit acknowledgment."};
    case 18:
        return {"The Archivist",
                string((choices & (1 << 17))
                           ? "Two witnesses describe a shared name without hearing each other."
                           : "The archive releases a pair of independently witnessed declarations.") +
                    "\n\n" +
                    "One card says \"I count the names.\" The other says \"I count the days.\" Laid "
                    "together, their torn edges make a ledger line. Zain sees how easy it was to "
                    "believe a single person had written everything.",
                "Who used the shared archive name?",
                {{{"First declaration", "Danish identifies his signed deposits as odd entries under the "
                                        "name Archivist. Clerk witnessed the declaration."},
                  {"Threat label",
                   "M19 displayed Danish. The boardroom order directed dispatch to borrow his name."},
                  {"Second declaration", "Zoya identifies her signed deposits as even entries under "
                                         "Archivist. A different clerk witnessed the declaration."},
                  {"Deposit series",
                   "Entries 01 through 08 inclusive. Odd and even entries alternate without gaps."},
                  {"Runner receipt", "Bilal accepted an envelope and relayed the text. No share of S14 "
                                     "appears in his records."},
                  {"Box K14", "A handwritten index reads 'Names to Danish. Dates to Zoya. Give both "
                              "halves to the workers.'"}}},
                {{{"Zoya", "I was only keeping spare copies.", 3,
                   "Even days were mine. If he missed one, I was supposed to take the ledger outside."},
                  {"Danish", "I had to write everything myself.", 1,
                   "Only the odd pages. I wanted to keep her out of your report."}}},
                "How many of entries 01 through 08 belong to Zoya?",
                "4",
                "02, 04, 06 and 08 are even.",
                {"Separate the borrowed family name from the two people signing the ledger.",
                 "Compare records 1 and 3. Challenge Zoya with record 3.",
                 "Puzzle answer 4. File F 2 1 3."},
                {"Faris alone", "Danish and Zoya", "Bilal and Sara"},
                2,
                1,
                3,
                "A draft charge arrives from upstairs. It ends at the relay desk. Bilal has already "
                "taken the laces out of his shoes.",
                "Which recommendation should accompany the findings?",
                "Trace the order past Bilal to its beneficiary",
                "Recommend charging only the messenger",
                "Separate the borrowed family name from the two people signing the ledger."};
    case 19:
        return {
            "What Remains",
            string((choices & (1 << 18))
                       ? "The prosecutor requests the settlement register before signing."
                       : "A single-name charge goes into the morning bundle. Bilal calls his mother.") +
                "\n\n" +
                "At sunrise Sara arrives with seventeen envelopes. Each contains a payslip and a blank "
                "line for an address. \"If you find the money,\" she says, \"please don't send it back "
                "to the office.\" Zain opens the last sealed register.",
            "Who received the diverted wages through the supplier?",
            {{{"Settlement receipt", "The three wage samples reached Kite Facilities account S14. S14 "
                                     "sent the full 10000 to account P9."},
              {"Camera and draft", "02:32 pasted reply. 02:33 corrected desk frame. 02:34 transfer "
                                   "completed. Sara operated PC-04 under threat."},
              {"Courier record", "BK-0904 was collected separately. It held the audit backup. VX-8821 "
                                 "was the visible copy."},
              {"Beneficial ownership", "Certified register and bank return identify Faris Siddiqui as "
                                       "sole owner of P9 and controller of Kite Facilities."},
              {"Order timeline",
               "01:19 print. 01:38 relay. 02:37 shared login. The last event has no verified operator."},
              {"Workers' roll", "Seventeen workers authorize a redacted release of both archive halves. "
                                "On the reverse are seventeen forwarding addresses."}}},
            {{{"Sara", "I nearly sent the money back through payroll. Can you show me where it went?", 1,
               "So the company sent it straight on to P9. Use the workers' addresses on the back."},
              {"Faris", "I have never owned that account.", 4,
               "It was supposed to close before the audit. Who kept the return?"}}},
            "How many minutes passed from the threat being sent to transfer completion?",
            "56",
            "From 01:38 to 02:00 is 22 minutes. Another 34 makes 56.",
            {"Follow the money one transaction beyond the supplier. The login is a different question.",
             "Compare records 1 and 4. Challenge Sara with record 1.",
             "Puzzle answer 56. File F 1 1 4."},
            {"Faris Siddiqui", "Bilal", "Sara Malik"},
            1,
            1,
            4,
            "Zain puts the payment trail beside the signed order. He leaves one field empty, the name "
            "behind the 02:37 login. Ayesha reads it twice. \"Good. We can live with a blank.\"",
            "What should Zain do with the case?",
            "Submit the findings and recommendation with a redacted copy",
            "Seal the inquiry pending identification of the R7 user",
            "Follow the money one transaction beyond the supplier. The login is a different question."};
    default:
        throw std::out_of_range("Unknown chapter");
    }
}
inline string resolution(int id)
{
    static const std::array<string, 6> results = {
        "Open file / The register goes into a steel drawer. Every Friday Sara phones to ask if a name "
        "has appeared in the empty field. On the third Friday Zain finally tells her what he should "
        "have said at the start. The file may never identify that operator.",
        "The scapegoat / Bilal signs the charge sheet. At the hearing his mother asks who paid for the "
        "second cup of tea. Nobody calls the director. A month later another worker gets a payslip from "
        "an empty office.",
        "Broken seal / Two gaps in custody let the defense challenge the recorder and the recovered "
        "pages together. The panel orders a new examination. Sara saves her bus ticket for the next "
        "hearing. This time she asks for a receipt.",
        "No forwarding address / The shared desk leaks the witness order. Sara remembers the first "
        "bulletin and withdraws her help. The bank inquiry proceeds without the family. Zain has their "
        "two statements and no safe way to call them back.",
        "Two hands / Zoya matches the label, recorder index and contact sheet against her sealed "
        "duplicate. Using the workers' signed roll, the panel releases both halves with names redacted "
        "and freezes P9. Seventeen envelopes reach seventeen doors. At the last one Danish is waiting "
        "for Sara. She hands him the string of a paper kite. For once neither of them has to let go.",
        "The Black Ledger / The panel clears Sara of planning the theft, refers Faris for prosecution "
        "and opens a review of Kamran and Zain. P9 is frozen. Sara sits beside Zain at the post office "
        "while he addresses the first envelope. There are sixteen more to go."};
    return results.at(id);
}
