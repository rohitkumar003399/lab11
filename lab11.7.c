#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};
struct RentalRecord {
    char gearName[60];
    char clientID[10];
    struct Date rentDate;
    int rentalDays;
    struct Date dueDate;
};
int isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}
int daysInMonth(int m, int y) {
    int md[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y)) return 29;
    return md[m - 1];
}
void computeDueDate(struct RentalRecord *r) {
    r->dueDate = r->rentDate;
    for (int i = 0; i < r->rentalDays; i++) {
        r->dueDate.day++;
        int dim = daysInMonth(r->dueDate.month, r->dueDate.year);
        if (r->dueDate.day > dim) {
            r->dueDate.day = 1;
            r->dueDate.month++;
            if (r->dueDate.month > 12) {
                r->dueDate.month = 1;
                r->dueDate.year++;
            }
        }
    }
}
long dateToDays(struct Date d) {
    long total = d.year * 365L + d.day;
    for (int m = 1; m < d.month; m++) total += daysInMonth(m, d.year);
    return total;
}
int main(void) {
    int count = 0;
    struct RentalRecord *recs = NULL;
    int addN;
    printf("Enter how many rentals to add: ");
    scanf("%d", &addN);

    for (int k = 0; k < addN; k++) {
        struct RentalRecord temp;
        printf("Enter equipment name: ");
        scanf("%59s", temp.gearName);
        printf("Enter client identifier: ");
        scanf("%9s", temp.clientID);
        printf("Enter rental day: ");
        scanf("%d", &temp.rentDate.day);
        printf("Enter rental month: ");
        scanf("%d", &temp.rentDate.month);
        printf("Enter rental year: ");
        scanf("%d", &temp.rentDate.year);
        printf("Enter rental duration in days: ");
        scanf("%d", &temp.rentalDays);

        int active = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(recs[i].clientID, temp.clientID) == 0) active++;
        }
        if (active >= 3) {
            printf("Error: Client %s already has 3 active rentals.\n", temp.clientID);
            continue;
        }
        computeDueDate(&temp);
        recs = realloc(recs, (size_t)(count + 1) * sizeof(struct RentalRecord));
        recs[count++] = temp;
    }
    int retIdx;
    printf("Enter return record index to remove (0 to %d, -1 to skip): ", count - 1);
    scanf("%d", &retIdx);
    if (retIdx >= 0 && retIdx < count) {
        for (int i = retIdx; i < count - 1; i++) recs[i] = recs[i + 1];
        count--;
        recs = realloc(recs, (size_t)(count > 0 ? count : 1) * sizeof(struct RentalRecord));
    }
    struct Date today;
    printf("Enter today's day: ");
    scanf("%d", &today.day);
    printf("Enter today's month: ");
    scanf("%d", &today.month);
    printf("Enter today's year: ");
    scanf("%d", &today.year);

    printf("\n%-20s %-10s %-12s %-12s\n", "Equipment", "Client", "Rent Date", "Due Date");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-10s %02d/%02d/%04d %02d/%02d/%04d\n",
               recs[i].gearName, recs[i].clientID,
               recs[i].rentDate.day, recs[i].rentDate.month, recs[i].rentDate.year,
               recs[i].dueDate.day, recs[i].dueDate.month, recs[i].dueDate.year);
        long late = dateToDays(today) - dateToDays(recs[i].dueDate);
        if (late > 0) {
            printf("  Overdue by %ld days -> Fine: Rs. %ld\n", late, late * 100L);
        }
    }
    free(recs);
    return 0;
}