#include <stdio.h>
#include <ctype.h>

struct Player {
    char handle[30];
    char role;
    int stamina;
    int aim;
    int defense;
    int mobility;
    float ratingScore;
};

int isSameHandle(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void printSquad(struct Player *arr, int n) {
    printf("\n%-15s %-8s %-8s %-8s %-8s %-8s %-10s\n",
           "Player", "Role", "Stamina", "Aim", "Defense", "Mobility", "Score");
    for (int i = 0; i < n; i++) {
        printf("%-15s %-8c %-8d %-8d %-8d %-8d %-10.2f\n",
               arr[i].handle, arr[i].role, arr[i].stamina, arr[i].aim,
               arr[i].defense, arr[i].mobility, arr[i].ratingScore);
    }
}

void printPlayerCard(struct Player *p) {
    printf("\n--- Top Player Card ---\n");
    printf("Player Name : %s\n", p->handle);
    printf("Role        : %c\n", p->role);
    printf("Score       : %.2f\n", p->ratingScore);
}

int main(void) {
    int n;
    printf("Enter number of players: ");
    scanf("%d", &n);

    struct Player squad[n];

    for (int i = 0; i < n; i++) {
        int dup;
        do {
            dup = 0;
            printf("Enter player %d name: ", i + 1);
            scanf("%29s", squad[i].handle);
            for (int j = 0; j < i; j++) {
                if (isSameHandle(squad[i].handle, squad[j].handle)) {
                    dup = 1;
                    printf("Duplicate player name! Enter again.\n");
                    break;
                }
            }
        } while (dup);

        printf("Enter player role (T for Tank, D for DPS, S for Support): ");
        scanf(" %c", &squad[i].role);

        while (1) {
            printf("Enter stamina (100 to 1000): ");
            scanf("%d", &squad[i].stamina);
            printf("Enter aim rating (10 to 100): ");
            scanf("%d", &squad[i].aim);
            printf("Enter defense rating (10 to 100): ");
            scanf("%d", &squad[i].defense);
            printf("Enter mobility rating (10 to 100): ");
            scanf("%d", &squad[i].mobility);

            if (squad[i].stamina >= 100 && squad[i].stamina <= 1000 &&
                squad[i].aim >= 10 && squad[i].aim <= 100 &&
                squad[i].defense >= 10 && squad[i].defense <= 100 &&
                squad[i].mobility >= 10 && squad[i].mobility <= 100) {
                break;
            }
            printf("Invalid ratings! Enter again.\n");
        }
    }

    for (int i = 0; i < n; i++) {
        squad[i].ratingScore = (squad[i].stamina * 0.3f) +
                               (squad[i].aim * 0.3f) +
                               (squad[i].defense * 0.2f) +
                               (squad[i].mobility * 0.2f);
    }

    int idx = 0, bestIdx = 0;
    while (idx < n) {
        if (squad[idx].ratingScore > squad[bestIdx].ratingScore) {
            bestIdx = idx;
        }
        idx++;
    }
    printf("\nHighest Score: %s (%.2f)\n", squad[bestIdx].handle, squad[bestIdx].ratingScore);

    int tanks = 0, dps = 0, sup = 0;
    for (int i = 0; i < n; i++) {
        if (squad[i].role == 'T' || squad[i].role == 't') tanks++;
        else if (squad[i].role == 'D' || squad[i].role == 'd') dps++;
        else if (squad[i].role == 'S' || squad[i].role == 's') sup++;
    }
    printf("Roles -> Tank: %d, DPS: %d, Support: %d\n", tanks, dps, sup);

    for (int i = 0; i < n; i++) {
        if (squad[i].ratingScore > 700.0f && squad[i].aim > 80) {
            printf("Standout warning: %s\n", squad[i].handle);
        }
    }

    printSquad(squad, n);
    printPlayerCard(&squad[bestIdx]);

    return 0;
}