#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct LoadSample {
    int hour;
    int minute;
    float loadPct;
};
int toMinutes(struct LoadSample s) {
    return s.hour * 60 + s.minute;
}
int main(void) {
    int n = 0;
    float highTh = 80.0f, lowTh = 15.0f;
    printf("Enter initial number of samples: ");
    scanf("%d", &n);
    printf("Enter high alert threshold: ");
    scanf("%f", &highTh);
    printf("Enter low alert threshold: ");
    scanf("%f", &lowTh);

    struct LoadSample *arr = malloc((size_t)n * sizeof(struct LoadSample));
    for (int i = 0; i < n; i++) {
        while (1) {
            printf("Enter sample %d hour: ", i + 1);
            scanf("%d", &arr[i].hour);
            printf("Enter sample %d minute: ", i + 1);
            scanf("%d", &arr[i].minute);
            printf("Enter sample %d load percentage: ", i + 1);
            scanf("%f", &arr[i].loadPct);

            if (arr[i].hour >= 0 && arr[i].hour <= 23 &&
                arr[i].minute >= 0 && arr[i].minute <= 59 &&
                (i == 0 || toMinutes(arr[i]) >= toMinutes(arr[i - 1]))) {
                break;
            }
            printf("Invalid time or earlier than previous sample.\n");
        }
    }
    int extra;
    printf("Enter how many samples to append: ");
    scanf("%d", &extra);
    if (extra > 0) {
        arr = realloc(arr, (size_t)(n + extra) * sizeof(struct LoadSample));
        for (int i = n; i < n + extra; i++) {
            printf("Enter sample %d hour: ", i + 1);
            scanf("%d", &arr[i].hour);
            printf("Enter sample %d minute: ", i + 1);
            scanf("%d", &arr[i].minute);
            printf("Enter sample %d load percentage: ", i + 1);
            scanf("%f", &arr[i].loadPct);
        }
        n += extra;
    }
    int delIdx;
    printf("Enter index to delete (0 to %d, -1 to skip): ", n - 1);
    scanf("%d", &delIdx);
    if (delIdx >= 0 && delIdx < n) {
        for (int i = delIdx; i < n - 1; i++) arr[i] = arr[i + 1];
        n--;
        arr = realloc(arr, (size_t)(n > 0 ? n : 1) * sizeof(struct LoadSample));
    }

    float maxL = arr[0].loadPct, minL = arr[0].loadPct, sumL = 0.0f;
    int maxI = 0, minI = 0, highCnt = 0, lowCnt = 0, streak = 0, maxStreak = 0;

    for (int i = 0; i < n; i++) {
        sumL += arr[i].loadPct;
        if (arr[i].loadPct > maxL) { maxL = arr[i].loadPct; maxI = i; }
        if (arr[i].loadPct < minL) { minL = arr[i].loadPct; minI = i; }
        if (arr[i].loadPct > highTh) {
            highCnt++;
            streak++;
            if (streak > maxStreak) maxStreak = streak;
        } else {
            streak = 0;
        }
        if (arr[i].loadPct < lowTh) lowCnt++;
        if (i > 0 && fabsf(arr[i].loadPct - arr[i - 1].loadPct) > 25.0f) {
            printf("Jump or drop greater than 25%% between sample %d and %d\n", i, i + 1);
        }
    }
    printf("\nMaximum: %.1f%% at %02d:%02d | Minimum: %.1f%% at %02d:%02d\n",maxL, arr[maxI].hour, 
        arr[maxI].minute, minL, arr[minI].hour, arr[minI].minute);
    printf("Average: %.1f%% | Range: %.1f%%\n", sumL / n, maxL - minL);
    printf("High breaches: %d | Low breaches: %d | Longest high streak: %d\n",highCnt, lowCnt, maxStreak);

    free(arr);
    return 0;
}