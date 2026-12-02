#include <stdio.h>
#include <stdlib.h>

struct TripHire {
    char companyName[50];
    char vanType;
    int duration;
    char unit;
    float finalAmount;
};
int main(void) {
    int count = 0;
    int fleetS = 3, fleetM = 3, fleetL = 2;
    struct TripHire *trips = NULL;
    int q;
    printf("Enter number of hire requests: ");
    scanf("%d", &q);

    for (int i = 0; i < q; i++) {
        struct TripHire t;
        printf("Enter company name: ");
        scanf("%49s", t.companyName);
        printf("Enter van type (S for Small, M for Medium, L for Large): ");
        scanf(" %c", &t.vanType);
        printf("Enter rental duration: ");
        scanf("%d", &t.duration);
        printf("Enter duration unit (H for hours, D for days): ");
        scanf(" %c", &t.unit);

        if (t.vanType == 'S') {
            if (fleetS <= 0) { printf("No Small van available.\n"); continue; }
            fleetS--;
        } else if (t.vanType == 'M') {
            if (fleetM <= 0) { printf("No Medium van available.\n"); continue; }
            fleetM--;
        } else if (t.vanType == 'L') {
            if (fleetL <= 0) { printf("No Large van available.\n"); continue; }
            fleetL--;
        } else {
            printf("Invalid van type.\n");
            continue;
        }
        float rate = 0.0f;
        if (t.unit == 'H' || t.unit == 'h') {
            rate = (t.vanType == 'S') ? 400.0f : (t.vanType == 'M') ? 650.0f : 1000.0f;
        } else {
            rate = (t.vanType == 'S') ? 6000.0f : (t.vanType == 'M') ? 9500.0f : 14000.0f;
        }
        float base = rate * t.duration;
        int daysEq = (t.unit == 'D' || t.unit == 'd') ? t.duration : (t.duration / 24);
        float disc = 0.0f;
        if (daysEq > 7) disc = 0.10f;
        else if (daysEq > 3) disc = 0.05f;

        float afterDisc = base * (1.0f - disc);
        t.finalAmount = afterDisc * 1.16f;

        trips = realloc(trips, (size_t)(count + 1) * sizeof(struct TripHire));
        trips[count++] = t;

        printf("Invoice -> %s: Base %.2f, Discount %.0f%%, Plus 16%% Tax = Rs. %.2f\n",t.companyName,
             base, disc * 100.0f, t.finalAmount);
    }
    int totalHrs = 0, maxHrs = -1, maxIdx = 0;
    float totalRev = 0.0f, revS = 0.0f, revM = 0.0f, revL = 0.0f;
    for (int i = 0; i < count; i++) {
        struct TripHire *p = &trips[i];
        int hrs = (p->unit == 'D' || p->unit == 'd') ? p->duration * 24 : p->duration;
        totalHrs += hrs;
        totalRev += p->finalAmount;
        if (hrs > maxHrs) { maxHrs = hrs; maxIdx = i; }
        if (p->vanType == 'S') revS += p->finalAmount;
        else if (p->vanType == 'M') revM += p->finalAmount;
        else if (p->vanType == 'L') revL += p->finalAmount;
    }
    if (count > 0) {
        printf("\nTotal Hours: %d | Average Hours: %.1f\n", totalHrs, (float)totalHrs / count);
        printf("Longest hire: %s (%d hours)\n", trips[maxIdx].companyName, maxHrs);
        printf("Revenue -> Total: Rs. %.2f (Small: %.2f, Medium: %.2f, Large: %.2f)\n",totalRev, revS, revM, revL);
    }
    free(trips);
    return 0;
}