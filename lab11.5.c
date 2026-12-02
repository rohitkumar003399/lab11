#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Participant {
    char *fullName;
    char regCode[15];
    char seatCode[12];
    int roomNo;
};
int isValidCode(const char *code) {
    int len = (int)strlen(code);
    if (len < 6 || len > 12) return 0;
    for (int i = 0; i < len; i++) {
        if (!isalnum((unsigned char)code[i])) return 0;
    }
    return 1;
}
int sameCodeIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] && b[i]) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}
void assignSeats(struct Participant *arr, int count, int cap) {
    for (int i = 0; i < count; i++) {
        int room = (i / cap) + 1;
        int seat = (i % cap) + 1;
        arr[i].roomNo = room;
        snprintf(arr[i].seatCode, sizeof(arr[i].seatCode), "R%d-S%02d", room, seat);
    }
}
void sortByCode(struct Participant *arr, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(arr[i].regCode, arr[j].regCode) > 0) {
                struct Participant tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }
}
int main(void) {
    int count = 0, capPerRoom = 3;
    printf("Initial participants and room capacity: ");
    scanf("%d %d", &count, &capPerRoom);

    struct Participant *list = malloc((size_t)count * sizeof(struct Participant));
    for (int i = 0; i < count; i++) {
        char buf[100];
        printf("Name and Code for %d: ", i + 1);
        scanf(" %99[^\n]", buf);
        list[i].fullName = malloc(strlen(buf) + 1);
        strcpy(list[i].fullName, buf);
        while (1) {
            scanf("%14s", list[i].regCode);
            int dup = 0;
            for (int k = 0; k < i; k++) {
                if (sameCodeIgnoreCase(list[i].regCode, list[k].regCode)) dup = 1;
            }
            if (isValidCode(list[i].regCode) && !dup) break;
            printf("Invalid or duplicate code. Enter again: ");
        }
    }
    int addCount;
    printf("Add how many more participants: ");
    scanf("%d", &addCount);
    if (addCount > 0) {
        list = realloc(list, (size_t)(count + addCount) * sizeof(struct Participant));
        for (int i = count; i < count + addCount; i++) {
            char buf[100];
            printf("Name: ");
            scanf(" %99[^\n]", buf);
            list[i].fullName = malloc(strlen(buf) + 1);
            strcpy(list[i].fullName, buf);
            printf("Code: ");
            scanf("%14s", list[i].regCode);
        }
        count += addCount;
    }
    sortByCode(list, count);
    assignSeats(list, count, capPerRoom);
    char search[15];
    printf("Search code: ");
    scanf("%14s", search);
    for (int i = 0; i < count; i++) {
        if (sameCodeIgnoreCase(list[i].regCode, search)) {printf("Found: %s -> Room %d, Seat %s\n",
            list[i].fullName, list[i].roomNo, list[i].seatCode);
        }
    }
    int remIdx;
    printf("Remove index (0 to %d, -1 to skip): ", count - 1);
    scanf("%d", &remIdx);
    if (remIdx >= 0 && remIdx < count) {
        free(list[remIdx].fullName);
        for (int i = remIdx; i < count - 1; i++) {
            list[i] = list[i + 1];
        }
        count--;
        list = realloc(list, (size_t)(count > 0 ? count : 1) * sizeof(struct Participant));
        sortByCode(list, count);
        assignSeats(list, count, capPerRoom);
    }
    printf("\nSeating Plan:\n");
    for (int i = 0; i < count; i++) {printf("Room %d | %s | %-12s | %s\n",
        list[i].roomNo, list[i].seatCode, list[i].regCode, list[i].fullName);
    }
    for (int i = 0; i < count; i++) free(list[i].fullName);
    free(list);
    return 0;
}