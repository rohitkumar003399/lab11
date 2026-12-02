#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Date {
    int month;
    int year;
};
struct Item {
    char itemName[40];
    int stockQty;
    float unitPrice;
    int minStock;
    struct Date batchDate;
};
int sameName(const char *a, const char *b) {
    int i = 0;
    while (a[i] && b[i]) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}
int main(void) {
    int n = 0;
    struct Item *inv = NULL;
    int choice;
    do {
        printf("\n1.Add 2.Remove 3.Sell 4.Restock 5.Report 0.Exit: ");
        scanf("%d", &choice);
        if (choice == 1) {
            struct Item it;
            printf("Enter item name: ");
            scanf("%39s", it.itemName);
            printf("Enter stock quantity: ");
            scanf("%d", &it.stockQty);
            printf("Enter unit price: ");
            scanf("%f", &it.unitPrice);
            printf("Enter minimum stock level: ");
            scanf("%d", &it.minStock);
            printf("Enter batch month: ");
            scanf("%d", &it.batchDate.month);
            printf("Enter batch year: ");
            scanf("%d", &it.batchDate.year);

            int dup = 0;
            for (int i = 0; i < n; i++) {
                if (sameName(inv[i].itemName, it.itemName)) dup = 1;
            }
            if (dup) {
                printf("Duplicate item skipped.\n");
            } else {
                inv = realloc(inv, (size_t)(n + 1) * sizeof(struct Item));
                inv[n++] = it;
            }
        } else if (choice == 2) {
            int idx;
            printf("Enter index to remove (0 to %d): ", n - 1);
            scanf("%d", &idx);
            if (idx >= 0 && idx < n) {
                for (int i = idx; i < n - 1; i++) inv[i] = inv[i + 1];
                n--;
                inv = realloc(inv, (size_t)(n > 0 ? n : 1) * sizeof(struct Item));
            }
        } else if (choice == 3) {
            char name[40];
            int qty;
            printf("Enter item name: ");
            scanf("%39s", name);
            printf("Enter sell quantity: ");
            scanf("%d", &qty);
            for (int i = 0; i < n; i++) {
                if (sameName(inv[i].itemName, name)) {
                    if (qty > inv[i].stockQty) {
                        printf("Insufficient stock.\n");
                    } else {
                        inv[i].stockQty -= qty;
                        printf("Bill: Rs. %.2f\n", qty * inv[i].unitPrice);
                    }
                }
            }
        } else if (choice == 4) {
            char name[40];
            int qty;
            printf("Enter item name: ");
            scanf("%39s", name);
            printf("Enter restock quantity: ");
            scanf("%d", &qty);
            for (int i = 0; i < n; i++) {
                if (sameName(inv[i].itemName, name)) inv[i].stockQty += qty;
            }
        } else if (choice == 5) {
            int curM, curY;
            printf("Enter current month: ");
            scanf("%d", &curM);
            printf("Enter current year: ");
            scanf("%d", &curY);

            float totVal = 0.0f, bestVal = -1.0f;
            int bestIdx = -1;
            long curMonths = curY * 12L + curM;

            for (int i = 0; i < n; i++) {
                float val = inv[i].stockQty * inv[i].unitPrice;
                totVal += val;
                if (val > bestVal) { bestVal = val; bestIdx = i; }
                if (inv[i].stockQty < inv[i].minStock) {
                    printf("Low stock: %s (%d)\n", inv[i].itemName, inv[i].stockQty);
                }
                long itemM = inv[i].batchDate.year * 12L + inv[i].batchDate.month;
                if (itemM - curMonths <= 3) {
                    printf("Review or expiry soon: %s (%02d/%d)\n",
                        inv[i].itemName, inv[i].batchDate.month, inv[i].batchDate.year);
                }
            }
            printf("Total Inventory Value: Rs. %.2f\n", totVal);
            if (bestIdx >= 0) {
                printf("Highest value item: %s (Rs. %.2f)\n", inv[bestIdx].itemName, bestVal);
            }
        }
    } while (choice != 0);
    printf("\nFinal Inventory:\n");
    for (int i = 0; i < n; i++) {
        printf("%-15s Quantity: %-4d Price: %.2f\n", inv[i].itemName, inv[i].stockQty, inv[i].unitPrice);
    }
    free(inv);
    return 0;
}