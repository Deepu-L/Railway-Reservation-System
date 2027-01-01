# Train Ticket Booking and Waitlist Allocation System

A modular, menu-driven C application modeling fixed-capacity seat reservation and First-In-First-Out (FIFO) waiting-list promotion for **Train 16517 - KSR Bengaluru Express**.

Developed for **Ability Enhancement Course: Project Management using Git (25BCSL307A)**, Department of Artificial Intelligence & Machine Learning, **AMC Engineering College, Bengaluru** (VTU).

- **Author:** Deepu L (`1AM25AI037`)
- **Repository:** https://github.com/Deepu-L/Railway-Reservation-System

## Key Features

- **Encapsulated system state** using a `BookingSystem` structure (no global mutable variables).
- **Fixed-capacity coach chart** (`SEAT_CAPACITY = 6`) storing seat codes (`C1-01` to `C1-06`), occupancy flags, and traveler details.
- **Dynamic FIFO waitlist queue** (`WAITLIST_LIMIT = 5`) implemented as a singly linked list with `head` and `tail` pointers for O(1) enqueue and dequeue.
- **Auto-generated PNR references** starting from `PNR5001`.
- **Automatic seat promotion** on ticket cancellation: the earliest waitlisted traveler is immediately assigned the released seat.
- **Ticket lookup** by either Traveler ID or PNR across both confirmed seats and the waiting list (displaying current `WL-k` position).
- **Safe input handling** using `fgets` and `strtol` to reject non-numeric menu/ID/age entries and blank text fields cleanly.
- **Boundary checks** for duplicate Traveler IDs, full coach, full waiting list, invalid cancellations, and waitlist-only cancellations.
- **Clean memory management** releasing every dynamically allocated queue node on exit.

## Project Structure

```text
.
├── train_booking.c            # Main C source code (C11, zero globals)
├── Makefile                   # Build, run, test, and clean targets
├── tests/
│   ├── demo_input.txt         # Full booking, waitlist, search & promotion scenario
│   └── empty_queue_input.txt  # Non-numeric input & empty-queue cancellation test
├── outputs/
│   ├── sample_run.txt         # Captured output for demo_input.txt
│   └── empty_queue_cancel.txt # Captured output for empty_queue_input.txt
└── README.md
```

## Build & Run

```bash
gcc -Wall -Wextra -Werror -std=c11 -pedantic -o train_booking train_booking.c
./train_booking
```

Or using `make`:

```bash
make
make run
```

## Menu Options

1. **Book New Ticket** – Allocates the lowest open seat or queues the request in FIFO order.
2. **Cancel Confirmed Ticket** – Frees the seat and promotes the front waitlisted traveler (if any).
3. **Search Ticket (ID or PNR)** – Looks up a traveler's confirmation status, seat code, or waitlist position.
4. **View Reservation Chart** – Displays all coach seats (`C1-01` to `C1-06`) with occupancy summary.
5. **View Waiting List Queue** – Displays waitlisted travelers in strict FIFO arrival order.
6. **Exit** – Releases all dynamically allocated queue memory and terminates cleanly.

## Complexity Summary

| Operation | Time Complexity | Notes |
| --- | --- | --- |
| Find open seat | O(S) | Linear scan across `SEAT_CAPACITY` seats |
| Check duplicate ID | O(S + W) | Scans seats and waitlist linked list |
| Enqueue / Dequeue | O(1) | Uses `tail` and `head` pointers |
| Cancel booking | O(S) | Linear seat lookup; promotion is O(1) |
| Search ticket | O(S + W) | Matches by Traveler ID or PNR |
| View chart / waitlist | O(S) / O(W) | Single pass over each structure |
