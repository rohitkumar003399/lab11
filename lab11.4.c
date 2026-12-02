#include <stdio.h>

struct Machine {
    char machineName[30];
    char machineType;
    float powerWatts;
    int isActive;
    int level;
    float hoursToday;
};

void toggleMachine(struct Machine *m) {
    if (m->isActive) {
        m->isActive = 0;
        m->level = 0;
    } else {
        m->isActive = 1;
        m->level = 3;
    }
}

void setIntensity(struct Machine *m, int newLevel) {
    if (!m->isActive) {
        printf("Machine %s is turned off.\n", m->machineName);
        return;
    }
    if (newLevel < 0 || newLevel > 5) {
        printf("Invalid intensity level.\n");
        return;
    }
    m->level = newLevel;
}

float calcEnergyKWh(struct Machine *m, float hours) {
    if (!m->isActive) return 0.0f;
    return (m->powerWatts * hours * (m->level / 5.0f)) / 1000.0f;
}

void addRuntime(struct Machine *m, float hours) {
    if (m->isActive && hours > 0) {
        m->hoursToday += hours;
    }
}

void printMachineStatus(struct Machine *m) {
    printf("%s [%c] : %s (Level %d) : %.1f Watts : %.1f hours\n",
           m->machineName, m->machineType, m->isActive ? "Active" : "Idle",
           m->level, m->powerWatts, m->hoursToday);
}

void shutdownAll(struct Machine *machines, int n) {
    for (int i = 0; i < n; i++) {
        (machines + i)->isActive = 0;
        (machines + i)->level = 0;
    }
}

int main(void) {
    int n;
    printf("Enter number of machines: ");
    scanf("%d", &n);

    struct Machine list[n];
    for (int i = 0; i < n; i++) {
        printf("Enter machine name: ");
        scanf("%29s", list[i].machineName);
        printf("Enter machine type (T for Treadmill, C for Cycle, R for Rower): ");
        scanf(" %c", &list[i].machineType);
        printf("Enter power in watts: ");
        scanf("%f", &list[i].powerWatts);
        printf("Enter active status (1 for active, 0 for idle): ");
        scanf("%d", &list[i].isActive);
        printf("Enter intensity level (0 to 5): ");
        scanf("%d", &list[i].level);
        printf("Enter hours used today: ");
        scanf("%f", &list[i].hoursToday);
    }
    if (n > 0) {
        toggleMachine(&list[0]);
        setIntensity(&list[0], 4);
        addRuntime(&list[0], 1.5f);
    }
    int activeCount = 0;
    float totalWatts = 0.0f, maxWatts = -1.0f;
    int maxPowerIdx = -1, maxHourIdx = 0;
    float totalKWh = 0.0f;
    for (int i = 0; i < n; i++) {
        struct Machine *ptr = &list[i];
        if (ptr->isActive) {
            activeCount++;
            totalWatts += ptr->powerWatts;
            if (ptr->powerWatts > maxWatts) {
                maxWatts = ptr->powerWatts;
                maxPowerIdx = i;
            }
        }
        if (ptr->hoursToday > list[maxHourIdx].hoursToday) {
            maxHourIdx = i;
        }
        totalKWh += calcEnergyKWh(ptr, ptr->hoursToday);
        printMachineStatus(ptr);
    }

    printf("\nActive machines: %d\n", activeCount);
    if (maxPowerIdx >= 0) {
        printf("Highest wattage machine: %s\n", list[maxPowerIdx].machineName);
    } else {
        printf("Highest wattage machine: None\n");
    }
    printf("Total active power: %.1f Watts\n", totalWatts);

    if (n > 0 && list[maxHourIdx].hoursToday > 6.0f) {
        printf("Maintenance warning: %s ran %.1f hours\n",
               list[maxHourIdx].machineName, list[maxHourIdx].hoursToday);
    }

    printf("Total daily electricity cost: Rs. %.2f\n", totalKWh * 20.0f);

    shutdownAll(list, n);
    return 0;
}