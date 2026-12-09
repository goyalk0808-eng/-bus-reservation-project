#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_SEATS 20
#define FARE 450
#define ROUTE "Delhi to Jaipur"
#define FILE_NAME "bus_data.txt"

struct Seat {
    int booked;
    int age;
    char name[30];
};

struct Seat seats[TOTAL_SEATS];

void resetSeat(int i) {
    seats[i].booked = 0;
    seats[i].age = 0;
    strcpy(seats[i].name, "-");
}

void saveData() {
    FILE *fp = fopen(FILE_NAME, "w");
    int i;
    if (fp == NULL) {
        printf("Error: could not save data!\n");
        return;
    }
    for (i = 0; i < TOTAL_SEATS; i++) {
        fprintf(fp, "%d %d %s\n", seats[i].booked, seats[i].age, seats[i].name);
    }
    fclose(fp);
}

void loadData() {
    FILE *fp = fopen(FILE_NAME, "r");
    int i;
    for (i = 0; i < TOTAL_SEATS; i++) {
        resetSeat(i);
    }
    if (fp == NULL) {
        return;
    }
    for (i = 0; i < TOTAL_SEATS; i++) {
        if (fscanf(fp, "%d %d %29[^\n]", &seats[i].booked, &seats[i].age, seats[i].name) != 3) {
            resetSeat(i);
        }
    }
    fclose(fp);
}

int getNumber(char message[], int min, int max) {
    int num, result;
    while (1) {
        printf("%s", message);
        result = scanf("%d", &num);
        if (result == EOF) {
            exit(0);
        }
        if (result != 1) {
            while (getchar() != '\n');
            num = min - 1;
        }
        if (num >= min && num <= max) {
            return num;
        }
        printf("Invalid input! Enter a number between %d and %d.\n", min, max);
    }
}

void showSeats() {
    int i, available = 0;
    printf("\n------- SEAT AVAILABILITY -------\n");
    printf("   [ ] = Available    [X] = Booked\n\n");
    for (i = 0; i < TOTAL_SEATS; i++) {
        if (seats[i].booked == 1) {
            printf(" %02d[X] ", i + 1);
        } else {
            printf(" %02d[ ] ", i + 1);
            available++;
        }
        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }
    printf("\nAvailable seats: %d | Booked seats: %d\n", available, TOTAL_SEATS - available);
}

void bookSeat() {
    int seatNo;
    showSeats();
    seatNo = getNumber("\nEnter seat number to book: ", 1, TOTAL_SEATS);

    if (seats[seatNo - 1].booked == 1) {
        printf("Sorry! Seat %d is already booked.\n", seatNo);
        return;
    }

    printf("Enter passenger name: ");
    scanf(" %29[^\n]", seats[seatNo - 1].name);
    seats[seatNo - 1].age = getNumber("Enter passenger age: ", 1, 120);
    seats[seatNo - 1].booked = 1;
    saveData();

    printf("\n========== BUS TICKET ==========\n");
    printf("Passenger : %s\n", seats[seatNo - 1].name);
    printf("Age       : %d\n", seats[seatNo - 1].age);
    printf("Seat No   : %d\n", seatNo);
    printf("Route     : %s\n", ROUTE);
    printf("Fare      : Rs. %d\n", FARE);
    printf("================================\n");
    printf("Seat booked successfully!\n");
}

void cancelSeat() {
    int seatNo;
    seatNo = getNumber("Enter seat number to cancel: ", 1, TOTAL_SEATS);

    if (seats[seatNo - 1].booked == 0) {
        printf("Seat %d is not booked.\n", seatNo);
        return;
    }

    printf("Booking of %s on seat %d cancelled.\n", seats[seatNo - 1].name, seatNo);
    resetSeat(seatNo - 1);
    saveData();
}

void showPassengers() {
    int i, count = 0;
    printf("\n------- PASSENGER LIST -------\n");
    printf("%-6s %-20s %s\n", "Seat", "Name", "Age");
    for (i = 0; i < TOTAL_SEATS; i++) {
        if (seats[i].booked == 1) {
            printf("%-6d %-20s %d\n", i + 1, seats[i].name, seats[i].age);
            count++;
        }
    }
    if (count == 0) {
        printf("No bookings yet.\n");
    } else {
        printf("\nTotal passengers: %d | Total fare: Rs. %d\n", count, count * FARE);
    }
}

int main() {
    int choice;

    loadData();

    printf("===================================\n");
    printf("     BUS RESERVATION SYSTEM\n");
    printf("     Route: %s\n", ROUTE);
    printf("===================================\n");

    do {
        printf("\n========== MENU ==========\n");
        printf("1. View Seat Availability\n");
        printf("2. Book a Seat\n");
        printf("3. Cancel a Booking\n");
        printf("4. View Passenger List\n");
        printf("5. Exit\n");
        choice = getNumber("Enter your choice: ", 1, 5);

        switch (choice) {
            case 1:
                showSeats();
                break;
            case 2:
                bookSeat();
                break;
            case 3:
                cancelSeat();
                break;
            case 4:
                showPassengers();
                break;
            case 5:
                printf("Thank you for using Bus Reservation System!\n");
                break;
        }
    } while (choice != 5);

    return 0;
}
