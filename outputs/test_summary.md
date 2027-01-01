# Verification & Test Summary

Compiled with:
```bash
gcc -Wall -Wextra -Werror -std=c11 -pedantic -o train_booking train_booking.c
```
Compiler result: **0 warnings, 0 errors**.

| Test | Scenario | Input | Verified Result | Output Log |
| --- | --- | --- | --- | --- |
| 1 | Confirm bookings with open seats | IDs `201`–`206` | `PNR5001`–`PNR5006` assigned to `C1-01`–`C1-06` | `outputs/sample_run.txt` |
| 2 | Reject duplicate Traveler ID | ID `201` | `[Error] ID 201 already exists.` | `outputs/sample_run.txt` |
| 3 | Queue overflow bookings FIFO | IDs `207`–`211` | Assigned `WL-1` to `WL-5` | `outputs/sample_run.txt` |
| 4 | Reject when waitlist is full | ID `212` | `[Rejected] Coach and waitlist are full.` | `outputs/sample_run.txt` |
| 5 | Search by ID or PNR | `202`, `PNR5008` | Displays `CONFIRMED C1-02` / `WL-2` | `outputs/sample_run.txt` |
| 6 | Cancel unknown or waitlisted ID | `999`, `208` | `[Error] No confirmed booking for ID ...` | `outputs/sample_run.txt` |
| 7 | Cancel confirmed (queue non-empty) | `202`, `205` | Promoted `207` (`C1-02`) and `208` (`C1-05`) | `outputs/sample_run.txt` |
| 8 | Non-numeric & invalid choice | `abc`, `9` | Clear integer/range error; loop continues | `outputs/empty_queue_cancel.txt` |
| 9 | Cancel confirmed (queue empty) | `301` | Seat `C1-01` marked `[AVAILABLE]` | `outputs/empty_queue_cancel.txt` |
| 10 | Exit & free queue memory | `5` | `Memory freed. Bye!` (exit code `0`) | Both logs |
