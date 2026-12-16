# Clean Install, Cleanup and Recovery

- **Date:** 2026-12-16
- **Console:** original PS4, firmware 9.00, GoldHEN 2.4b18.7
- **Purpose:** a procedure that works on the current console and can be repeated after a reset, with the risks written down first.

Labels: **[Reported]** from a project README. **[General knowledge]** common PS4 practice that I have not verified in this session; check it before acting. **[Unknown]** not stated by sources.

---

## 1. Danger: do not delete Wine folders over FTP

WinePS4's README says: "Don't delete `/data/WinePS4` over FTP: `prefix/dosdevices/z:` is a link to the whole console, and an FTP client that follows it deletes elsewhere or never finishes." [Reported]

OrbisDesk is also Wine-based, so the same link is probable in its folders. [Hypothesis] That is a likely reason why leftover directories "do not remove properly".

- Do **not** delete a Wine or OrbisDesk folder with FileZilla or any FTP client, and do not use a "delete recursively" function.
- Use the app's own removal command (WinePS4: **Settings > System > Remove WinePS4's files**, then delete the app). [Reported]
- For leftovers of OrbisDesk, **list only**: open `/data` in the FTP client, do not open any folder named `dosdevices` or `z:`, and send me the folder names. I will tell you what each is. Nothing is deleted until we agree.
- If you decide to reset the console, a full initialisation removes everything safely (section 4).

## 2. Requirements

| Item | Needed | Status |
|---|---|---|
| Firmware | 9.00 | Yours. WinePS4, PCPS4 and OrbisDesk do not state a supported firmware. [Unknown] The first install tests it. |
| GoldHEN | 2.4b18.7 with the FTP server enabled | Yours. The Package Installer is part of GoldHEN. [Reported] |
| Laptop | Any FTP program (FileZilla or WinSCP from the official site) | To install |
| Same network | Laptop and PS4 | Yours |
| Free space | Check the release page for the package size; the Windows files take about a minute to copy on first start | [Unknown] size |
| USB keyboard | Recommended: without one programs get no Enter, Esc, Tab or arrow keys | Optional |

Your usual way of starting the jailbreak and GoldHEN after each console restart is yours; I will not guess it.

## 3. Clean install steps (repeatable)

1. Start the console and load GoldHEN as usual. Do not sign in to PlayStation Network and do not update the firmware.
2. Enable GoldHEN's FTP server. Note the IP address and port it shows.
3. On the laptop, download `WinePS4-vXX.YY.pkg` from https://github.com/iHaiDeeZ/WinePS4/releases/latest . Note the version number.
4. Connect the FTP program to the console, copy the `.pkg` to `/data/pkg`.
5. On the console: **GoldHEN > Package Installer**, install it. [Reported]
6. Start **WinePS4** from the home screen. The first start copies Windows' files into `/data/WinePS4/prefix` and takes about a minute. [Reported]
7. Copy `wine-probe.exe` to `/data` (for example `/data/probes/`), open it from **Files** in WinePS4 (Cross twice, or Square and **Run**). [Reported]
8. Copy `probe-report.txt` (it appears next to the program) and `/data/WinePS4/wine.log` to the laptop and send them.
9. Last: run `mem-probe.exe` the same way. It can crash the app or restart the console. Close everything else first.
10. Close WinePS4 with **Start > Power > Exit to the PS4 menu**, not the PS button. [Reported]

Write down the WinePS4 version, the date and what happened, even when it fails.

## 4. Recovery

| Situation | What to do |
|---|---|
| App frozen | WinePS4 writes `hang.log` after 6 seconds of freeze. [Reported] Wait a minute, then close it with OPTIONS + touch pad held, or restart the console. Send me `hang.log` and `wine.log`. |
| Console frozen | Hold the power button until it turns off, then restart. [General knowledge] Reload GoldHEN as usual. |
| App will not start | Delete and reinstall the app. Your files in `/data/WinePS4` stay. [Reported] If it keeps failing, remove the files through WinePS4's own setting first. |
| App icon or database problems | The PS4's safe mode has a "Rebuild Database" option that does not erase data. [General knowledge] |
| Need a clean console | **Settings > Initialization > Initialize PS4** (full). It erases everything on the console including games, saves and `/data`. It should keep the installed firmware, so 9.00 stays. [General knowledge, verify before doing] |

**Do not** use the safe-mode option "Initialize PS4 (Reinstall System Software)". It needs a system-software file from a USB drive, and the file Sony publishes is the latest version, not 9.00; installing it would remove the ability to run homebrew. [General knowledge, verify before doing]

### Before any reset

- Back up what you want to keep (saves, screenshots, anything under `/data` you made) to a USB drive.
- Make sure you can reload GoldHEN on 9.00 after the reset with your usual method. Do not start the reset until you have confirmed that.
- Have the WinePS4 `.pkg`, the probe programs and this document on the laptop.
- After the reset, repeat section 3. No step depends on the old installation.

## 5. What not to do

- Do not use WinePS4's "Start without Steam" option for LEGO Batman. It relies on a Steam API emulator, and this project does not use emulators or workarounds for the game's protection.
- Do not run any program that you have not received from the project or built yourself from source you can read.
- Do not sign in to PlayStation Network or update the firmware on this console.
- Do not delete folders on the console that this document does not name.

## Sources

- WinePS4 README: https://github.com/iHaiDeeZ/WinePS4
- PCPS4 INSTALL: https://github.com/Skysbed/PCPS4
