#include <stdio.h>
#include <ctype.h>

struct Address {
    char street[40];
    char city[30];
    char postalCode[10];
};
struct TimeStamp {
    int hour;
    int minute;
    int second;
};
struct ParcelBooking {
    int bookingID;
    char senderName[30];
    struct Address destAddress;
    struct TimeStamp bookingTime;
    struct TimeStamp estimatedTime;
    float weightKg;
    float fee;
};
void swapBookings(struct ParcelBooking *a, struct ParcelBooking *b) {
    struct ParcelBooking temp = *a;
    *a = *b;
    *b = temp;
}
void printBookingComparison(struct ParcelBooking *a, struct ParcelBooking *b) {
    printf("\n%-16s %-20s %-20s\n", "Field", "Order 1", "Order 2");
    printf("%-16s %-20d %-20d\n", "Booking ID", a->bookingID, b->bookingID);
    printf("%-16s %-20s %-20s\n", "Sender", a->senderName, b->senderName);
    printf("%-16s %-20s %-20s\n", "City", a->destAddress.city, b->destAddress.city);
    printf("%-16s %-20s %-20s\n", "Postal Code", a->destAddress.postalCode, b->destAddress.postalCode);
    printf("%-16s %-20.2f %-20.2f\n", "Fee", a->fee, b->fee);
}
int main(void) {
    struct ParcelBooking b1, b2;
    printf("Booking 1 ID: ");
    scanf("%d", &b1.bookingID);
    printf("Sender: ");
    scanf("%29s", b1.senderName);
    printf("Street: ");
    scanf("%39s", b1.destAddress.street);
    printf("City: ");
    scanf("%29s", b1.destAddress.city);
    printf("Postal Code: ");
    scanf("%9s", b1.destAddress.postalCode);
    printf("Hour: ");
    scanf("%d", &b1.bookingTime.hour);
    printf("Minute: ");
    scanf("%d", &b1.bookingTime.minute);
    printf("Second: ");
    scanf("%d", &b1.bookingTime.second);
    printf("Weight: ");
    scanf("%f", &b1.weightKg);
    printf("Fee: ");
    scanf("%f", &b1.fee);
    printf("\nBooking 2 ID: ");
    scanf("%d", &b2.bookingID);
    printf("Sender: ");
    scanf("%29s", b2.senderName);
    printf("Street: ");
    scanf("%39s", b2.destAddress.street);
    printf("City: ");
    scanf("%29s", b2.destAddress.city);
    printf("Postal Code: ");
    scanf("%9s", b2.destAddress.postalCode);
    printf("Hour: ");
    scanf("%d", &b2.bookingTime.hour);
    printf("Minute: ");
    scanf("%d", &b2.bookingTime.minute);
    printf("Second: ");
    scanf("%d", &b2.bookingTime.second);
    printf("Weight: ");
    scanf("%f", &b2.weightKg);
    printf("Fee: ");
    scanf("%f", &b2.fee);
    int cmp = 0;
    for (int i = 0; b1.destAddress.city[i] != '\0' && b2.destAddress.city[i] != '\0'; i++) {
        char c1 = (char)tolower((unsigned char)b1.destAddress.city[i]);
        char c2 = (char)tolower((unsigned char)b2.destAddress.city[i]);
        if (c1 != c2) {
            cmp = (c1 < c2) ? -1 : 1;
            break;
        }
    }
    if (cmp < 0) printf("First city: %s\n", b1.destAddress.city);
    else if (cmp > 0) printf("First city: %s\n", b2.destAddress.city);
    else printf("Cities are equal.\n");
    int i = 0;
    while (b1.destAddress.postalCode[i] != '\0') {
        if (!isdigit((unsigned char)b1.destAddress.postalCode[i])) {
            printf("Order 1 postal code: Invalid\n");
            break;
        }
        i++;
    }
    i = 0;
    while (b2.destAddress.postalCode[i] != '\0') {
        if (!isdigit((unsigned char)b2.destAddress.postalCode[i])) {
            printf("Order 2 postal code: Invalid\n");
            break;
        }
        i++;
    }
    long s1 = b1.bookingTime.hour * 3600L + b1.bookingTime.minute * 60L + b1.bookingTime.second;
    long s2 = b2.bookingTime.hour * 3600L + b2.bookingTime.minute * 60L + b2.bookingTime.second;
    if (s1 < s2) printf("Earlier booking: %s\n", b1.senderName);
    else if (s2 < s1) printf("Earlier booking: %s\n", b2.senderName);
    else printf("Same booking time.\n");
    printf("Before swap: %s vs %s\n", b1.senderName, b2.senderName);
    swapBookings(&b1, &b2);
    printf("After swap : %s vs %s\n", b1.senderName, b2.senderName);
    int mins;
    do {
        printf("Enter minutes to add (1-180): ");
        scanf("%d", &mins);
    } while (mins < 1 || mins > 180);
    b1.estimatedTime = b1.bookingTime;
    b1.estimatedTime.minute += mins;
    while (b1.estimatedTime.minute >= 60) {
        b1.estimatedTime.minute -= 60;
        b1.estimatedTime.hour++;
    }
    if (b1.estimatedTime.hour >= 24) {
        b1.estimatedTime.hour %= 24;
        printf("Order 1: Next day arrival\n");
    }
    b2.estimatedTime = b2.bookingTime;
    b2.estimatedTime.minute += mins;
    while (b2.estimatedTime.minute >= 60) {
        b2.estimatedTime.minute -= 60;
        b2.estimatedTime.hour++;
    }
    if (b2.estimatedTime.hour >= 24) {
        b2.estimatedTime.hour %= 24;
        printf("Order 2: Next day arrival\n");
    }
    printBookingComparison(&b1, &b2);
    float fees[2] = {b1.fee, b2.fee};
    float high = fees[0], low = fees[0];
    for (int k = 1; k < 2; k++) {
        if (fees[k] > high) high = fees[k];
        if (fees[k] < low) low = fees[k];
    }
    printf("Higher fee difference: Rs. %.2f\n", high - low);
    return 0;
}