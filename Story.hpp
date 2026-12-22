#pragma once
#include <array>
#include <stdexcept>
#include <string>
namespace ledger
{
using std::string;
using std::to_string;
struct Record
{
    string title, body;
};
struct Witness
{
    string name, first;
    int proof;
    string reply;
};
struct Chapter
{
    string title, opening, objective;
    std::array<Record, 6> records;
    std::array<Witness, 2> people;
    string question, answer, why;
    std::array<string, 3> hints, options;
    int finding, a, b;
    string conclusion, decision, left, right, partner;
};
#include "LaterActs.hpp"
inline Chapter scene(int chapter, int choices)
{
    if (chapter >= 4)
        return later(chapter, choices);
    if (chapter == 0)
        return {
            "The open session",
            "03:17 AM. Zain Mirza finds a dismissal letter in the finance printer. The name at the top "
            "is Ali Khan, the analyst who normally sits here. Ali is still outside in the rain, waiting "
            "for someone to let him back in.\n\n"
            "Ayesha Noor, your partner, calls. 'At 02:34 a restricted file called ACQUISITION.ZIP left "
            "PC-04 under Ali's name. HR thinks he stole it. Before they sack him, find out how it left. "
            "I'll handle HR.'",
            "How did the archive leave PC-04? Separate the account from the person using it.",
            {{{"PC-04 / session",
               "02:10  The ALI.K session resumed at the keyboard. No new password or sign-in. This same "
               "session began at 18:40."},
              {"Lobby / frame 810",
               "23:58  Ali leaves carrying a blue folder. This camera cannot see the east door."},
              {"Device log", "02:15  Removable drive VX-8821 attached as E: on PC-04. No second "
                             "attachment on this station."},
              {"Copy receipt",
               "02:34  PC-04 completed a local copy of ACQUISITION.ZIP to VX-8821. 842 MB written."},
              {"Printer queue", "03:02  Pending disciplinary action. Author: Director's office. Basis: "
                                "account name. The first guard report was logged at 03:09."},
              {"Desk photograph", "An empty coffee cup hides a yellow adhesive label. On the underside "
                                  "Zain reads '47 / DO NOT RETIRE'. He photographs it."}}},
            {{{"Ali", "I signed out before I went downstairs. I remember reaching for the mouse.", 1,
               "Ali looks down. 'The printer froze. I went for help and left the session open. I "
               "thought I "
               "would be gone a minute.'"},
              {"Bilal", "I rang management at 03:09. That was the first they knew of it.", 5,
               "'Then how did they print that before I called?' Bilal looks up at the dome camera."}}},
            "How many whole minutes passed between drive attachment and copy completion?",
            "19",
            "02:34 minus 02:15 gives a 19-minute window.",
            {"Find the USB device log and copy receipt.",
             "Look at records 3 and 4. Then challenge Ali with record 1.",
             "19 minutes. Cite 1 and 4 for the open session and completed copy."},
            {"Ali must have entered his password",
             "Someone used an existing session for a local USB copy", "The file was sent by email"},
            2,
            1,
            4,
            "The file went to a USB drive through Ali's open session. We still need to identify the "
            "operator. A guard hands Zain a still. A woman sits in Ali's "
            "chair. A phone glows against her cheek.",
            "Kamran, the inquiry director, wants the machine back. Which record should Zain preserve "
            "first?",
            "Preserve the original camera reel",
            "Secure a signed copy of the premature dismissal notice",
            "I checked the print service. It runs independently of Ali's login. His account could stay "
            "open without printing anything."};
    if (chapter == 1)
        return {
            "The woman in the footage",
            string("The guard recognizes Sara Malik, who signs out the office drives. She asks Zain to "
                   "shut the door. "
                   "'Is my brother Danish in trouble too?' she "
                   "asks.\n\n") +
                ((choices & 1) ? "The original reel shows her waiting for a call."
                               : "The signed notice is safe. Ayesha salvaged two frames before the "
                                 "recorder rotated.") +
                " The recorder runs behind the office clock.",
            "Identify the operator. Pair the desk frame with the transfer event. Get Sara's response.",
            {{{"Camera calibration", "At 03:00 master time CAM-04 displayed 02:56. The offset was "
                                     "constant. CAM-03 uses master time."},
              {"CAM-04 / frame 2771", "02:29 camera time. Sara Malik alone at PC-04, hand on mouse. "
                                      "Copy dialog shows VX-8821. The office mirror shows no one else."},
              {"East entrance", "01:45 master. Sara's badge opened the door. 01:52 master. CAM-03 shows "
                                "Sara entering finance alone."},
              {"Device register",
               "18:30 previous evening. Sara signed out VX-8821. The next line on the scan is cropped."},
              {"Transfer event",
               "02:34 master. The same copy shown in frame 2771 completes from PC-04 to VX-8821."},
              {"Preserved evidence", (choices & 1)
                                         ? "Original audio: 'He said he would call me when the light "
                                           "went out.' Sara looks towards the recorder."
                                         : "Signed notice: the office requested immediate reassignment "
                                           "of the employee number after dismissal."}}},
            {{{"Sara", "I left at nine. I never went back.", 2,
               "'Stop there. That is my brother's number on the screen. If I tell you what I did, will "
               "you find Danish?'"},
              {"Hamza", "The picture is five minutes too early.", 1,
               "'Four minutes slow. So the camera saw the copy one minute before it completed. I was "
               "reading raw time.'"}}},
            "What master time corresponds to frame 2771? Use HH:MM.",
            "02:33",
            "Add four minutes to the camera reading. The transfer was still running.",
            {"Compare the clocks before reading the desk frame.",
             "The desk camera is slow. Add four minutes. Present frame 2771 to Sara.",
             "02:33. Cite 2 and 5. A camera proves presence, not motive."},
            {"Sara operated the copying workstation", "Ali operated it because his name appears",
             "Sara planned the entire breach"},
            1,
            2,
            5,
            "Sara lets go of the phone. 'They told me to take the files out, or my brother would pay "
            "for what they found in payroll.'",
            "Zain can promise discretion or put her statement on the official channel.",
            "Keep the promise and contact Sara privately",
            "Record her name on the shared incident channel",
            "I recovered the calibration sheet. Use master time for your conclusion. The camera "
            "timestamp itself stays unchanged."};
    if (chapter == 2)
        return {
            "The message",
            string("A phone vibrates inside the evidence bag. Zain reads the contact name twice. Danish "
                   "Malik. ") +
                ((choices & 2) ? "Sara gives him the original conversation. 'You kept your word.'"
                               : "Sara saw her name in the incident bulletin. She refuses another call. "
                                 "Ayesha retrieves the recipient's archived copy.") +
                "\n\nThe last draft claims the files were already on the drive two minutes before the "
                "copy finished. Was there another transfer?",
            "Determine why the draft was early. Pair the printed instruction with the revision history.",
            {{{"Message M19",
               "01:38  Display name: Danish. 'Take the drive. Delete the records. Or your brother "
               "answers for payroll.' The message came through a company relay."},
              {"Three saved drafts",
               "01:57 I cannot do this.\n02:18 I have access.\n02:32 The files are on the drive. I will "
               "bring it tomorrow.\nLast edit: paste from template 61. No delivery receipt."},
              {"Receipt attachment",
               "receipt.jpg / first bytes 50 4B 03 04. Indexing is paused pending type identification."},
              {"Signature guide",
               "JPEG begins FF D8 FF. PDF begins 25 50 44 46. ZIP begins 50 4B 03 04."},
              {"Order 61 / carbon copy",
               "01:19  Printed instruction: paste this reply while copying. 'The files are on the "
               "drive. I will bring it tomorrow.' The author field was torn off."},
              {"Personal thread",
               (choices & 2)
                   ? "Sara: 'Danish called me Little Kite. He never used my name.' A photo shows his "
                     "badge NX-0047."
                   : "The archive omits family photographs. A payroll reference remains: NX-0047."}}},
            {{{"Zoya", "That draft is proof somebody finished earlier.", 2,
               "'A paste? Then I was wrong. The carbon paper tray might still have the instruction "
               "underneath.'"},
              {"Bilal", "If the phone says Danish, it must be Danish.", 1,
               "'We use that relay for switchboard shifts. The name stays the same when the duty "
               "officer changes.'"}}},
            "Which container matches receipt.jpg? Enter JPEG, PDF or ZIP.",
            "ZIP",
            "The ZIP header contradicts the extension. Inside, the index lists NX-0047 and a recorder "
            "backup.",
            {"Read the two attachment records side by side.",
             "Match the first four bytes. Then compare the carbon copy with the pasted text.",
             "ZIP. Cite 2 and 5. Timing a paste does not time a completed transfer."},
            {"Danish personally wrote the threat", "A second successful copy is proven",
             "A prewritten reply was pasted before completion"},
            3,
            2,
            5,
            "Ayesha reads the personnel record aloud. 'Danish Malik. Status: deceased. Eight months "
            "ago.' Sara's last message arrives: 'Who was I talking to?'",
            "Only one request can reach the night clerk before shift change.",
            "Preserve the relay routing history",
            "Request the original personnel amendment",
            "The drafts never left the machine. Look for what someone wanted Sara to say, and when "
            "those words first existed."};
    return {
        "The impossible login",
        string("Zain pins a badge photograph beside the personnel record. Both say NX-0047. A login "
               "under that number "
               "appears in the overnight activity log. ") +
            ((choices & 4)
                 ? "Ayesha sends the preserved route. It ends at the company's own reception desk."
                 : "Ayesha sends a personnel amendment. The signature belongs to a departmental "
                   "stamp.") +
            "\n\nKamran wants a name before he goes upstairs. 'Give me something I can say on camera.'",
        "State what the login proves. Cite the personnel entry and the verified authentication event.",
        {{{"Personnel file", "NX-0047 / Danish Malik. Company status changed to deceased eight months "
                             "ago. Civil confirmation field blank."},
          {"Activity export", "A forwarded spreadsheet says '02:37 Danish in office'. No device or "
                              "source column. File digest ends 77AC."},
          {"Signed server record",
           "02:37 master / successful authentication NX-0047. Session issued through shared terminal "
           "R7. No individual verification. Digest ends 9B42."},
          {"Archive verification", "Trusted fingerprint suffix 9B42. Copy A ends 77AC. Copy B ends "
                                   "9B42. Shortened values are for this classroom puzzle only."},
          {"Night clerk", (choices & 4) ? "R7 sent M19 under a shared desk identity. Three people had "
                                          "access. Next lead: the duty roster."
                                        : "The death flag was entered in bulk with sixteen other "
                                          "records. Next lead: the original roster."},
          {"Recorder index", "The second line lists BK-0904. It is a backup drive for the recorder, not "
                             "a second attachment on PC-04. Destination: Meridian House."}}},
        {{{"Kamran", "The spreadsheet puts Danish inside the building.", 3,
           "'So the machine recorded an account and no face. Keep that sentence in your report.'"},
          {"Ayesha", "My first instinct was to call the family.", 1,
           "'An internal flag with no civil confirmation. I will check who filed it before I make that "
           "call.'"}}},
        "Which copy matches the trusted fingerprint suffix? Enter A or B.",
        "B",
        "Only B matches this exercise's reference. A matching record still cannot identify a person.",
        {"Read the archived fingerprint before trusting a forwarded file.",
         "Compare the final four characters, then ask who could use R7.",
         "B. Cite 1 and 3. The account was active. The operator is unknown."},
        {"Danish has been proved alive",
         "NX-0047 authenticated after the recorded death. Operator unknown", "Sara used the account"},
        2,
        1,
        3,
        "Zain writes two lines. One records the login. The other leaves the operator blank. For the "
        "first time all night, Kamran has nothing to add.",
        "Where should the unredacted lead go?",
        "Keep it with Ayesha under restricted review",
        "Send the lead to the shared investigation team",
        "The system checked credentials. It has no way to recognize Danish's face. Check the supplied "
        "fingerprint before you trust the export."};
}
} // namespace ledger
