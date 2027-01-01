/*
 * Train Ticket Booking and Waitlist Allocation System
 * Course: Project Management using Git (25BCSL307A)
 * Author: Deepu L (USN: 1AM25AI037)
 * Dept. of Artificial Intelligence & Machine Learning
 * AMC Engineering College, Bengaluru
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEAT_CAPACITY   6
#define WAITLIST_LIMIT  5
#define NAME_SIZE       48
#define CITY_SIZE       28
#define PNR_SIZE        16
#define LINE_SIZE       128
#define TRAIN_LABEL     "16517 - KSR Bengaluru Express"
#define COACH_CODE      "C1"

typedef struct {
    int travelerId;
    int age;
    char pnr[PNR_SIZE];
    char fullName[NAME_SIZE];
    char source[CITY_SIZE];
    char destination[CITY_SIZE];
} Traveler;

typedef struct {
    char seatCode[8];
    int isBooked;
    Traveler occupant;
} CoachSeat;

typedef struct QueueNode {
    Traveler traveler;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head;
    QueueNode *tail;
    int count;
} WaitQueue;

typedef struct {
    CoachSeat seats[SEAT_CAPACITY];
    WaitQueue waitlist;
    int nextPnrNum;
} BookingSystem;

static void trimNewline(char *text) {
    size_t len = strlen(text);
    while (len > 0 &&
           (text[len - 1] == '\n' || text[len - 1] == '\r')) {
        text[--len] = '\0';
    }
}

static int readLine(const char *prompt, char *buffer, size_t size) {
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    trimNewline(buffer);
    return 1;
}

static int readInteger(const char *prompt, int *outValue) {
    char line[LINE_SIZE];
    char *endPtr = NULL;
    long val;

    while (1) {
        if (!readLine(prompt, line, sizeof(line))) {
            return 0;
        }
        val = strtol(line, &endPtr, 10);
        while (endPtr != NULL && isspace((unsigned char)*endPtr)) {
            endPtr++;
        }
        if (endPtr != line && endPtr != NULL && *endPtr == '\0') {
            *outValue = (int)val;
            return 1;
        }
        printf("  [Error] Please enter a valid integer.\n");
    }
}

static int readNonEmpty(const char *prompt, char *dest, size_t size) {
    char line[LINE_SIZE];
    while (1) {
        if (!readLine(prompt, line, sizeof(line))) {
            return 0;
        }
        if (strlen(line) > 0) {
            strncpy(dest, line, size - 1);
            dest[size - 1] = '\0';
            return 1;
        }
        printf("  [Error] Input cannot be blank.\n");
    }
}

static void initSystem(BookingSystem *sys) {
    int i;
    for (i = 0; i < SEAT_CAPACITY; i++) {
        snprintf(sys->seats[i].seatCode,
                 sizeof(sys->seats[i].seatCode),
                 "%s-%02d", COACH_CODE, i + 1);
        sys->seats[i].isBooked = 0;
    }
    sys->waitlist.head = NULL;
    sys->waitlist.tail = NULL;
    sys->waitlist.count = 0;
    sys->nextPnrNum = 5001;
}

static void generatePnr(BookingSystem *sys, char *buf, size_t size) {
    snprintf(buf, size, "PNR%d", sys->nextPnrNum++);
}

static int findOpenSeat(const BookingSystem *sys) {
    int i;
    for (i = 0; i < SEAT_CAPACITY; i++) {
        if (!sys->seats[i].isBooked) {
            return i;
        }
    }
    return -1;
}

static int isDuplicateId(const BookingSystem *sys, int id) {
    int i;
    QueueNode *curr;

    for (i = 0; i < SEAT_CAPACITY; i++) {
        if (sys->seats[i].isBooked &&
            sys->seats[i].occupant.travelerId == id) {
            return 1;
        }
    }
    for (curr = sys->waitlist.head; curr != NULL; curr = curr->next) {
        if (curr->traveler.travelerId == id) {
            return 1;
        }
    }
    return 0;
}

static int enqueueTraveler(WaitQueue *q, const Traveler *t) {
    QueueNode *node;

    if (q->count >= WAITLIST_LIMIT) {
        return 0;
    }
    node = (QueueNode *)malloc(sizeof(QueueNode));
    if (node == NULL) {
        printf("  [Error] Memory allocation failed.\n");
        return 0;
    }
    node->traveler = *t;
    node->next = NULL;

    if (q->tail == NULL) {
        q->head = node;
        q->tail = node;
    } else {
        q->tail->next = node;
        q->tail = node;
    }
    q->count++;
    return 1;
}

static int dequeueTraveler(WaitQueue *q, Traveler *out) {
    QueueNode *front;

    if (q->head == NULL) {
        return 0;
    }
    front = q->head;
    if (out != NULL) {
        *out = front->traveler;
    }
    q->head = front->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(front);
    q->count--;
    return 1;
}

static void clearWaitQueue(WaitQueue *q) {
    while (dequeueTraveler(q, NULL)) {
        /* Release all remaining queued nodes. */
    }
}

static void bookNewTicket(BookingSystem *sys) {
    Traveler t;
    int seatIdx;

    if (!readInteger("Enter Traveler ID: ", &t.travelerId)) {
        return;
    }
    if (t.travelerId <= 0) {
        printf("  [Error] Traveler ID must be positive.\n");
        return;
    }
    if (isDuplicateId(sys, t.travelerId)) {
        printf("  [Error] Traveler ID %d already registered.\n",
               t.travelerId);
        return;
    }

    if (!readNonEmpty("Enter Full Name: ", t.fullName,
                      sizeof(t.fullName))) {
        return;
    }
    if (!readInteger("Enter Age: ", &t.age) ||
        t.age < 1 || t.age > 120) {
        printf("  [Error] Age must be between 1 and 120.\n");
        return;
    }
    if (!readNonEmpty("Enter Boarding Station: ", t.source,
                      sizeof(t.source))) {
        return;
    }
    if (!readNonEmpty("Enter Destination Station: ", t.destination,
                      sizeof(t.destination))) {
        return;
    }

    seatIdx = findOpenSeat(sys);
    if (seatIdx != -1) {
        generatePnr(sys, t.pnr, sizeof(t.pnr));
        sys->seats[seatIdx].isBooked = 1;
        sys->seats[seatIdx].occupant = t;
        printf("\n  Status : CONFIRMED\n");
        printf("  PNR    : %s | Seat: %s\n",
               t.pnr, sys->seats[seatIdx].seatCode);
        printf("  Route  : %s -> %s\n", t.source, t.destination);
    } else if (sys->waitlist.count < WAITLIST_LIMIT) {
        generatePnr(sys, t.pnr, sizeof(t.pnr));
        if (enqueueTraveler(&sys->waitlist, &t)) {
            printf("\n  Status   : WAITLISTED (WL-%d)\n",
                   sys->waitlist.count);
            printf("  PNR      : %s | ID: %d\n",
                   t.pnr, t.travelerId);
            printf("  Message  : Coach full; queued in FIFO order.\n");
        }
    } else {
        printf("\n  [Rejected] Coach and waitlist are both full.\n");
    }
}

static void cancelBooking(BookingSystem *sys) {
    int id, i;
    Traveler promoted;

    if (!readInteger("Enter Traveler ID to cancel: ", &id)) {
        return;
    }

    for (i = 0; i < SEAT_CAPACITY; i++) {
        if (sys->seats[i].isBooked &&
            sys->seats[i].occupant.travelerId == id) {
            printf("\n  Cancelled PNR %s (%s) from seat %s.\n",
                   sys->seats[i].occupant.pnr,
                   sys->seats[i].occupant.fullName,
                   sys->seats[i].seatCode);
            sys->seats[i].isBooked = 0;

            if (dequeueTraveler(&sys->waitlist, &promoted)) {
                sys->seats[i].isBooked = 1;
                sys->seats[i].occupant = promoted;
                printf("  Promoted  : %s (ID %d, %s)\n",
                       promoted.fullName, promoted.travelerId,
                       promoted.pnr);
                printf("  Assigned  : Seat %s (CONFIRMED)\n",
                       sys->seats[i].seatCode);
            } else {
                printf("  Seat %s is now available.\n",
                       sys->seats[i].seatCode);
            }
            return;
        }
    }

    printf("  [Error] No confirmed booking found for ID %d.\n", id);
}

static void searchTicket(const BookingSystem *sys) {
    char query[LINE_SIZE];
    int i, pos = 1, idQuery = -1;
    char *endPtr = NULL;
    QueueNode *curr;

    if (!readNonEmpty("Enter Traveler ID or PNR: ", query,
                      sizeof(query))) {
        return;
    }
    idQuery = (int)strtol(query, &endPtr, 10);
    if (endPtr == query || *endPtr != '\0') {
        idQuery = -1;
    }

    for (i = 0; i < SEAT_CAPACITY; i++) {
        const Traveler *t = &sys->seats[i].occupant;
        if (sys->seats[i].isBooked &&
            (strcmp(t->pnr, query) == 0 ||
             (idQuery > 0 && t->travelerId == idQuery))) {
            printf("\n  Status   : CONFIRMED | Seat: %s\n",
                   sys->seats[i].seatCode);
            printf("  PNR      : %s | ID: %d | Age: %d\n",
                   t->pnr, t->travelerId, t->age);
            printf("  Traveler : %s\n", t->fullName);
            printf("  Route    : %s -> %s\n",
                   t->source, t->destination);
            return;
        }
    }

    for (curr = sys->waitlist.head; curr != NULL; curr = curr->next) {
        const Traveler *t = &curr->traveler;
        if (strcmp(t->pnr, query) == 0 ||
            (idQuery > 0 && t->travelerId == idQuery)) {
            printf("\n  Status   : WAITLISTED (Position WL-%d)\n", pos);
            printf("  PNR      : %s | ID: %d | Age: %d\n",
                   t->pnr, t->travelerId, t->age);
            printf("  Traveler : %s\n", t->fullName);
            printf("  Route    : %s -> %s\n",
                   t->source, t->destination);
            return;
        }
        pos++;
    }

    printf("  [Info] No record found for '%s'.\n", query);
}

static void printSeatChart(const BookingSystem *sys) {
    int i, booked = 0;

    printf("\n--- RESERVATION CHART: %s ---\n", TRAIN_LABEL);
    for (i = 0; i < SEAT_CAPACITY; i++) {
        if (sys->seats[i].isBooked) {
            const Traveler *t = &sys->seats[i].occupant;
            printf("  %s | %s | ID:%d | %s (%d) | %s->%s\n",
                   sys->seats[i].seatCode, t->pnr, t->travelerId,
                   t->fullName, t->age, t->source, t->destination);
            booked++;
        } else {
            printf("  %s | [AVAILABLE]\n", sys->seats[i].seatCode);
        }
    }
    printf("Booked: %d/%d | Available: %d | Waitlisted: %d/%d\n",
           booked, SEAT_CAPACITY, SEAT_CAPACITY - booked,
           sys->waitlist.count, WAITLIST_LIMIT);
}

static void printWaitQueue(const BookingSystem *sys) {
    const QueueNode *curr = sys->waitlist.head;
    int pos = 1;

    printf("\n--- WAITING LIST QUEUE (FIFO) ---\n");
    if (curr == NULL) {
        printf("  Waiting list is currently empty.\n");
        return;
    }
    while (curr != NULL) {
        const Traveler *t = &curr->traveler;
        printf("  WL-%d | %s | ID:%d | %s (%d) | %s->%s\n",
               pos++, t->pnr, t->travelerId, t->fullName,
               t->age, t->source, t->destination);
        curr = curr->next;
    }
    printf("Total waiting: %d/%d\n",
           sys->waitlist.count, WAITLIST_LIMIT);
}

static void displayMenu(void) {
    printf("\n==============================================\n");
    printf("  TRAIN TICKET BOOKING & WAITLIST SYSTEM\n");
    printf("  Train: %s\n", TRAIN_LABEL);
    printf("==============================================\n");
    printf("  1. Book New Ticket\n");
    printf("  2. Cancel Confirmed Ticket\n");
    printf("  3. Search Ticket (ID or PNR)\n");
    printf("  4. View Reservation Chart\n");
    printf("  5. View Waiting List Queue\n");
    printf("  6. Exit\n");
}

int main(void) {
    BookingSystem sys;
    int choice;

    initSystem(&sys);

    while (1) {
        displayMenu();
        if (!readInteger("Select option (1-6): ", &choice)) {
            clearWaitQueue(&sys.waitlist);
            break;
        }
        switch (choice) {
            case 1:
                bookNewTicket(&sys);
                break;
            case 2:
                cancelBooking(&sys);
                break;
            case 3:
                searchTicket(&sys);
                break;
            case 4:
                printSeatChart(&sys);
                break;
            case 5:
                printWaitQueue(&sys);
                break;
            case 6:
                clearWaitQueue(&sys.waitlist);
                printf("\nMemory released. Exiting system. Goodbye!\n");
                return 0;
            default:
                printf("  [Error] Choose a valid option (1-6).\n");
                break;
        }
    }
    return 0;
}
