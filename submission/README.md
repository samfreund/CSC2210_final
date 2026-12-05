# CSC 2210 · Final submission

**Project:** WebRTC H.264 File Streamer · **Section:** 002  
**Author on record:** Sam Freund (`samfreund`)  
**Repository:** <https://github.com/samfreund/CSC2210_final>  
**Submission revision:** `csc2210-final`

| Item | File or location |
| --- | --- |
| Code, build, sample data | Repository root, `CMakeLists.txt`, `src/`, `www/`, `sample/demo.mp4` |
| Build and run instructions | [Project README](../README.md) |
| Team report and evidence appendix | [PDF](team-report.pdf), [editable Writer document](team-report.odt) |
| Presentation | [LibreOffice Impress deck](presentation.odp) |
| Demo backup | [Recording](demo-backup.mp4), [browser screenshot](demo-playback.png) |
| Individual reflection | Write and submit separately in Canvas; see prompts below |

## Before uploading

- Review the report and deck against the proposal actually approved by the instructor. The repository contains an implementation plan and a Week 11 work ticket, not the approval or a full team roster. Verify the roster, roles, and any scope changes before submission.
- Push the submission revision and give the instructor access to the repository. Submit the repo URL and `csc2210-final` (or the hash printed by `git rev-parse csc2210-final^{commit}`). If Canvas asks for a source ZIP, run `git archive --format=zip --prefix=CSC2210_final/ --output=../CSC2210_final-source.zip csc2210-final .gitignore CMakeLists.txt LICENSE README.md plan.txt src www sample`. The README explains how to obtain the separately pinned library.
- Ask a teammate to follow the README on their own computer and record that result; a build on the submission machine does not meet that requirement.
- The evidence appendix does not claim completion of the required five-test matrix or a leak diagnostic. Confirm with the instructor how to report the skipped testing requirement. Do not count inspection traces as passes.
- Check the AI-use log in the report. Add any earlier uses and a personal learning note based on what you actually traced, changed, or reproduced.

## Ten-minute presentation run of show

| Time | Slides | Speaker cue |
| --- | --- | --- |
| 0:00–1:00 | 1 | State who needs the streamer and why one viewer is enough for this prototype. |
| 1:00–4:00 | 2–3 | Start the sender from the repo root with `./build/sender sample/demo.mp4`. Open `http://localhost:8000/receiver.html`; show motion, connection state, and increasing `frames` or `framesDec`. From a second terminal run `./build/sender` to show the missing-argument usage error. If playback fails, play the backup and use slide 3 to point out the same evidence. |
| 4:00–7:30 | 4–6 | Follow one frame from the pipe to SRTP. Distinguish `Peer` composition from the Annex B helper. Show the stack/heap boundary and explain the comparison and jump sequence in the compiler output. |
| 7:30–9:00 | 7 | Separate the local demo, historical transport observation, and source inspection. Explain what was not tested and the callback ownership concern. |
| 9:00–10:00 | 8 | Name confirmed contributions. Each presenter supplies one genuine lesson and explains how they checked AI-assisted work. |
| Next 3 min | Questions | Be ready to explain the 3,000-tick increment, why the last NAL stays buffered, and why dropping one `shared_ptr` need not destroy an object. |

## Individual reflection · write 300–500 words

- Describe your own C++ and testing or inspection work. Name a file, function, or commit and what you personally changed or reviewed.
- Explain one technical lesson in your own words. A useful prompt: what must remain valid between two reads from the FFmpeg pipe, and why?
- Reconstruct a decision or bug you worked through: symptom, alternatives, change, and what evidence did or did not confirm the change.
- State where you used AI, if at all. Identify one suggestion you checked or changed, what you did to check it, and what you learned. Do not submit this checklist as your reflection.
