# Verification & Test Summary

Compiled with:
```bash
gcc -Wall -Wextra -Werror -std=c11 -pedantic -o train_booking train_booking.c
```
Compiler result: **0 warnings, 0 errors**.

| TC | Scenario | Input | Verified Result | Output Log |
| --- | --- | --- | --- | --- |
| 1 | Confirm booking with open seat | IDs `201`–`206` | Assigned `PNR5001`–`PNR5006` to `C1-01`–`C1-06` | `outputs/sample_run.txt` |
| 2 | Reject duplicate Traveler ID | ID `201` | `[Error] Traveler ID 201 already registered.` | `outputs/sample_run.txt` |
| 3 | Queue excess bookings in FIFO order | IDs `207`–`211` | Assigned `PNR5007`–`PNR5011` as `WL-1`–`WL-5` | `outputs/sample_run.txt` |
| 4 | Reject booking when waitlist is full | ID `212` | `[Rejected] Coach and waitlist are both full.` | `outputs/sample_run.txt` |
| 5 | Search confirmed ticket by ID | `202` | Displayed `CONFIRMED`, seat `C1-02`, `PNR5002` | `outputs/sample_run.txt` |
| 6 | Search waitlisted ticket by PNR | `PNR5008` | Displayed `WAITLISTED (Position WL-2)` | `outputs/sample_run.txt` |
| 7 | Cancel unknown Traveler ID | `999` | `[Error] No confirmed booking found for ID 999.` | `outputs/sample_run.txt` |
| 8 | Cancel waitlisted-only ID | `208` | `[Error] No confirmed booking found for ID 208.` | `outputs/sample_run.txt` |
| 9 | Cancel confirmed with non-empty queue | IDs `202`, `205` | Promoted `207` (`C1-02`) and `208` (`C1-05`) FIFO | `outputs/sample_run.txt` |
| 10 | Non-numeric & out-of-range menu input | `abc`, `9` | Clear integer/range errors; loop stays stable | `outputs/empty_queue_cancel.txt` |
| 11 | Cancel confirmed with empty queue | ID `301` | Seat `C1-01` marked `[AVAILABLE]` | `outputs/empty_queue_cancel.txt` |
| 12 | Exit & free dynamic queue memory | Option `6` | `Memory released. Exiting system. Goodbye!` | Both logs |
