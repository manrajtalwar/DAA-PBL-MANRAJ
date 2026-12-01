# SlotSmith — University Timetable & Classroom Allocation

A C++17 DAA project with a native Windows GUI that uses greedy decisions to assign teachers, schedule lectures and allocate classrooms.

## Features
- Load structured university data from a text file.
- Assign the first qualified teacher with remaining course capacity.
- Select the first feasible time slot and smallest fitting free room.
- View group, teacher or room schedules; verify clashes and room capacity.
- Export the generated timetable to CSV.

## Run on Windows
Install a MinGW-w64 g++ compiler (for example MSYS2 UCRT64), and ensure `g++ --version` works in your terminal. Open the repository folder in VS Code and run:

```powershell
.\build_windows.bat
```

Close the application before rebuilding. Keep `data/sample_term.txt` in its original location. Click Generate Timetable before viewing or verifying a schedule. Try `CSE3A`, `T02` or `A102` in the search box.

## Dataset and results
The fictional Shivalik Odd Term 2026 dataset contains 7 groups, 12 teachers, 33 courses, 8 rooms and 30 weekly slots. The sample run schedules 108 of 111 requested lectures, with one unassigned course and zero detected conflicts among scheduled lectures. Greedy does not guarantee full coverage or global optimality. Verification does not establish completeness.

## Algorithm analysis
Let L be requested lectures, S available slots, R rooms, C courses, T teachers and Q qualification entries. Teacher assignment takes O(T+C+Q) time. The scheduling phase has a conservative worst-case upper bound of O(L S R (L+1)): each candidate room can require a scan of the existing plan. Pairwise verification takes O(L²) time and O(1) auxiliary space. The generated plan requires O(L) storage, excluding input data. Viewing a timetable scans the plan and sorts matching records by slot.

## Repository structure
- `core.cpp`: data model, parsing, greedy scheduling and verification.
- `gui.cpp`: Win32 interface and button handlers.
- `build_windows.bat`: Windows build and launch script.
- `data/sample_term.txt`: synthetic input dataset.
- `docs/Project_Presentation.pptx`: evaluation presentation.
- `screenshots/`: example application output.

## Limitations
The current implementation does not optimize daily balance or guarantee full scheduling coverage. Input validation is basic. Teacher availability preferences, shared electives and advanced optimization are possible future extensions.

## Screenshots
![Timetable view](screenshots/timetable.png)
![Generation results](screenshots/generation.png)
