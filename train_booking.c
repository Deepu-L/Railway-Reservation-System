/* Railway Reservation and Waiting List System - Deepu L (1AM25AI037) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEAT_CAP   6
#define WAIT_CAP   5
#define TRAIN_NAME "16517 - KSR Bengaluru Express"

typedef struct {
    int id, age;
    char pnr[12], name[40], src[24], dst[24];
} Traveler;

typedef struct {
    char code[8]; int booked; Traveler t;
} CoachSeat;

typedef struct Node {
    Traveler t; struct Node *next;
} Node;

typedef struct {
    CoachSeat seats[SEAT_CAP];
    Node *head, *tail;
    int waitCount, nextPnr;
} BookingSystem;

static int readLine(const char *msg, char *buf, int n) {
    printf("%s", msg); fflush(stdout);
    if (!fgets(buf, n, stdin)) return 0;
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

static int readInt(const char *msg, int *out) {
    char buf[64], *end; long v;
    while (readLine(msg, buf, sizeof(buf))) {
        v = strtol(buf, &end, 10);
        if (end != buf && *end == '\0') { *out = (int)v; return 1; }
        printf("  [Error] Enter a valid integer.\n");
    }
    return 0;
}

static void initSystem(BookingSystem *s) {
    for (int i = 0; i < SEAT_CAP; i++) {
        snprintf(s->seats[i].code, 8, "C1-%02d", i + 1);
        s->seats[i].booked = 0;
    }
    s->head = s->tail = NULL; s->waitCount = 0; s->nextPnr = 5001;
}

static int isDuplicate(const BookingSystem *s, int id) {
    for (int i = 0; i < SEAT_CAP; i++)
        if (s->seats[i].booked && s->seats[i].t.id == id) return 1;
    for (Node *c = s->head; c; c = c->next)
        if (c->t.id == id) return 1;
    return 0;
}

static int enqueue(BookingSystem *s, Traveler t) {
    if (s->waitCount >= WAIT_CAP) return 0;
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) return 0;
    n->t = t; n->next = NULL;
    if (!s->tail) s->head = s->tail = n;
    else { s->tail->next = n; s->tail = n; }
    return ++s->waitCount;
}

static int dequeue(BookingSystem *s, Traveler *out) {
    if (!s->head) return 0;
    Node *f = s->head;
    if (out) *out = f->t;
    s->head = f->next;
    if (!s->head) s->tail = NULL;
    free(f); s->waitCount--; return 1;
}

static void bookTicket(BookingSystem *s) {
    Traveler t;
    if (!readInt("Traveler ID: ", &t.id) || t.id <= 0) return;
    if (isDuplicate(s, t.id)) {
        printf("  [Error] ID %d already exists.\n", t.id); return;
    }
    if (!readLine("Full Name: ", t.name, sizeof(t.name))) return;
    if (!readInt("Age: ", &t.age) || t.age < 1 || t.age > 120) return;
    if (!readLine("Source: ", t.src, sizeof(t.src))) return;
    if (!readLine("Destination: ", t.dst, sizeof(t.dst))) return;
    snprintf(t.pnr, sizeof(t.pnr), "PNR%d", s->nextPnr++);
    for (int i = 0; i < SEAT_CAP; i++) {
        if (!s->seats[i].booked) {
            s->seats[i].booked = 1; s->seats[i].t = t;
            printf("  CONFIRMED | %s | %s | %s->%s\n",
                   t.pnr, s->seats[i].code, t.src, t.dst);
            return;
        }
    }
    int pos = enqueue(s, t);
    if (pos) printf("  WAITLISTED (WL-%d) | %s\n", pos, t.pnr);
    else printf("  [Rejected] Coach and waitlist are full.\n");
}

static void cancelTicket(BookingSystem *s) {
    int id; Traveler next;
    if (!readInt("Cancel Traveler ID: ", &id)) return;
    for (int i = 0; i < SEAT_CAP; i++) {
        if (s->seats[i].booked && s->seats[i].t.id == id) {
            printf("  Cancelled %s (%s) from %s.\n",
                   s->seats[i].t.pnr, s->seats[i].t.name,
                   s->seats[i].code);
            if (dequeue(s, &next)) {
                s->seats[i].t = next;
                printf("  Promoted %s (%s) -> %s\n",
                       next.name, next.pnr, s->seats[i].code);
            } else {
                s->seats[i].booked = 0;
                printf("  Seat %s now AVAILABLE.\n", s->seats[i].code);
            }
            return;
        }
    }
    printf("  [Error] No confirmed booking for ID %d.\n", id);
}

static void searchTicket(const BookingSystem *s) {
    char q[32], *end; int pos = 1;
    if (!readLine("Search ID or PNR: ", q, sizeof(q))) return;
    long id = strtol(q, &end, 10);
    int isId = (end != q && *end == '\0');
    for (int i = 0; i < SEAT_CAP; i++) {
        const Traveler *t = &s->seats[i].t;
        if (s->seats[i].booked &&
            (!strcmp(t->pnr, q) || (isId && t->id == id))) {
            printf("  CONFIRMED %s | %s | %s | %s->%s\n",
                   s->seats[i].code, t->pnr, t->name, t->src, t->dst);
            return;
        }
    }
    for (Node *c = s->head; c; c = c->next, pos++) {
        if (!strcmp(c->t.pnr, q) || (isId && c->t.id == id)) {
            printf("  WL-%d | %s | %s | %s->%s\n",
                   pos, c->t.pnr, c->t.name, c->t.src, c->t.dst);
            return;
        }
    }
    printf("  [Info] No record found for '%s'.\n", q);
}

static void showStatus(const BookingSystem *s) {
    int used = 0, pos = 1;
    printf("\n--- COACH CHART: %s ---\n", TRAIN_NAME);
    for (int i = 0; i < SEAT_CAP; i++) {
        const Traveler *t = &s->seats[i].t;
        if (s->seats[i].booked) {
            printf("  %s | %s | ID:%d | %s | %s->%s\n",
                   s->seats[i].code, t->pnr, t->id,
                   t->name, t->src, t->dst);
            used++;
        } else printf("  %s | [AVAILABLE]\n", s->seats[i].code);
    }
    printf("Booked: %d/%d | Free: %d | Waiting: %d/%d\n", used,
           SEAT_CAP, SEAT_CAP - used, s->waitCount, WAIT_CAP);
    if (!s->head) printf("Waiting list: (empty)\n");
    for (Node *c = s->head; c; c = c->next)
        printf("  WL-%d | %s | ID:%d | %s | %s->%s\n", pos++,
               c->t.pnr, c->t.id, c->t.name, c->t.src, c->t.dst);
}

int main(void) {
    BookingSystem sys; int ch; initSystem(&sys);
    while (1) {
        printf("\n=== RAILWAY RESERVATION & WAITING LIST ===\n");
        printf("1.Book 2.Cancel 3.Search 4.Status 5.Exit\n");
        if (!readInt("Choice: ", &ch)) break;
        if (ch == 1) bookTicket(&sys);
        else if (ch == 2) cancelTicket(&sys);
        else if (ch == 3) searchTicket(&sys);
        else if (ch == 4) showStatus(&sys);
        else if (ch == 5) { printf("Memory freed. Bye!\n"); break; }
        else printf("  [Error] Choose 1-5.\n");
    }
    while (dequeue(&sys, NULL)) {}
    return 0;
}
