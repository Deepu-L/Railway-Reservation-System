# Railway Reservation and Waiting List System

A concise, modular menu-driven C11 program modeling fixed-capacity seat reservation and FIFO waiting-list promotion for **Train 16517 - KSR Bengaluru Express**.

Developed for **Project Management using Git (25BCSL307A)**, Department of AI & ML, **AMC Engineering College, Bengaluru** (VTU).

- **Author:** Deepu L (`1AM25AI037`)
- **Repository:** https://github.com/Deepu-L/Railway-Reservation-System

## Features

- Encapsulated `BookingSystem` state (no global mutable variables).
- Fixed coach seats (`SEAT_CAP = 6`: `C1-01` to `C1-06`) stored in an array of structures.
- Bounded FIFO waiting list (`WAIT_CAP = 5`) using a singly linked list (`head`/`tail`, O(1) enqueue & dequeue).
- Sequential PNR generation starting from `PNR5001`.
- Automatic promotion of the front waitlisted traveler on confirmed-ticket cancellation.
- Ticket search by Traveler ID or PNR (shows confirmed seat or live `WL-k` position).
- Safe line-based input validation (`fgets` + `strtol`) for non-numeric input, duplicate IDs, full coach/waitlist, and invalid cancellations.
- Full dynamic memory cleanup before exit.

## Build & Run

```bash
gcc -Wall -Wextra -Werror -std=c11 -pedantic -o train_booking train_booking.c
./train_booking
```

Or with `make`:

```bash
make && make run
```

## Menu

`1.Book  2.Cancel  3.Search  4.Status  5.Exit`

## Files

- `train_booking.c` — Complete C11 implementation (186 lines, 3 printable pages)
- `Makefile` — Build, run, test, and clean targets
- `tests/` — Automated test inputs (`demo_input.txt`, `empty_queue_input.txt`)
- `outputs/` — Verified captured outputs (`sample_run.txt`, `empty_queue_cancel.txt`, `test_summary.md`)
