#include <stdio.h>
#include <stdlib.h>

struct Zone {
    int zoneID;
    int entries;
    int exits;
    int isOpen;
};
int main(void) {
    int n, maxCap;
    printf("Enter initial number of zones: ");
    scanf("%d", &n);
    printf("Enter maximum parking capacity: ");
    scanf("%d", &maxCap);

    struct Zone *zones = malloc((size_t)n * sizeof(struct Zone));
    for (int i = 0; i < n; i++) {
        zones[i].zoneID = i + 1;
        zones[i].entries = 0;
        zones[i].exits = 0;
        zones[i].isOpen = 1;
    }
    int choice;
    do {
        printf("\n1.Enter 2.Exit 3.Add Zone 4.Close Zone 5.Report 0.Exit: ");
        scanf("%d", &choice);
        int totEnt = 0, totExt = 0;
        for (int i = 0; i < n; i++) {
            totEnt += zones[i].entries;
            totExt += zones[i].exits;
        }
        int inside = totEnt - totExt;

        if (choice == 1) {
            int z, c;
            printf("Enter zone index (0 to %d): ", n - 1);
            scanf("%d", &z);
            printf("Enter vehicle count: ");
            scanf("%d", &c);
            if (z >= 0 && z < n && zones[z].isOpen && c > 0) {
                if (inside + c > maxCap) {
                    printf("Rejected: Exceeds maximum capacity.\n");
                } else {
                    zones[z].entries += c;
                    if ((inside + c) >= (int)(maxCap * 0.9f)) {
                        printf("Warning: Occupancy at 90%% or above!\n");
                    }
                }
            } else {
                printf("Zone closed or invalid.\n");
            }
        } else if (choice == 2) {
            int z, c;
            printf("Enter zone index (0 to %d): ", n - 1);
            scanf("%d", &z);
            printf("Enter vehicle count: ");
            scanf("%d", &c);
            if (z >= 0 && z < n && c > 0 &&
                zones[z].exits + c <= zones[z].entries && inside - c >= 0) {
                zones[z].exits += c;
            } else {
                printf("Rejected: Invalid exit count.\n");
            }
        } else if (choice == 3) {
            zones = realloc(zones, (size_t)(n + 1) * sizeof(struct Zone));
            zones[n].zoneID = n + 1;
            zones[n].entries = 0;
            zones[n].exits = 0;
            zones[n].isOpen = 1;
            n++;
        } else if (choice == 4) {
            int z;
            printf("Enter zone index to close: ");
            scanf("%d", &z);
            if (z >= 0 && z < n) zones[z].isOpen = 0;
        } else if (choice == 5) {
            for (int i = 0; i < n - 1; i++) {
                for (int j = i + 1; j < n; j++) {
                    if (zones[j].entries > zones[i].entries) {
                        struct Zone tmp = zones[i];
                        zones[i] = zones[j];
                        zones[j] = tmp;
                    }
                }
            }
            printf("Inside: %d / %d | Total entries: %d\n", inside, maxCap, totEnt);
            for (int i = 0; i < n; i++) {
                float pct = (totEnt > 0) ? (zones[i].entries * 100.0f / totEnt) : 0.0f;
                printf("Zone %d [%s]: Entries=%d Exits=%d Share=%.1f%%\n",
                    zones[i].zoneID, zones[i].isOpen ? "OPEN" : "CLOSED",
                       zones[i].entries, zones[i].exits, pct);
            }
        }
    } while (choice != 0);
    free(zones);
    return 0;
}