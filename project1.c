#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Movie {
    int id;
    char title[50];
    char time[20];
    int totalSeats;
    int bookedSeats;
    int seats[500];
    struct Movie *next;
};

struct Booking {
    char userName[50];
    int movieId;
    int seatNo;
    struct Booking *next;
};



void addMovie(struct Movie **head) {
    struct Movie *newNode = (struct Movie *)malloc(sizeof(struct Movie));
    printf("Enter movie ID: ");
    scanf("%d", &newNode->id);
    printf("Enter movie name: ");
    scanf(" %[^\n]", newNode->title);
    printf("Enter show time: ");
    scanf(" %[^\n]", newNode->time);
    printf("Enter total seats (Max 500): ");
    scanf("%d", &newNode->totalSeats);

    newNode->bookedSeats = 0;
    for (int i = 0; i < newNode->totalSeats; i++)
        newNode->seats[i] = 0;

    newNode->next = *head;
    *head = newNode;

    printf("\n Movie added successfully\n");
}

void displayMovies(struct Movie *head) {
    if (head == NULL) {
        printf("\nNo movies available\n");
        return;
    }

    printf("\n Available Movies:\n");
    while (head != NULL) {
        printf("ID: %d | %s | Time: %s | Booked: %d/%d\n",head->id, head->title, head->time,head->bookedSeats, head->totalSeats);
        head = head->next;
    }

}

void bookTicket(struct Movie *head, struct Booking **bookings) {
    int id, seatNo;
    char name[50];

    if (head == NULL) {
        printf("\nNo movies available.\n");
        return;
    }

    displayMovies(head);
    printf("\nEnter movie ID to book: ");
    scanf("%d", &id);

    struct Movie *temp = head;
    while (temp != NULL && temp->id != id)
        temp = temp->next;

    if (temp == NULL) {
        printf(" Movie not found!\n");
        return;
    }

    printf("Enter your name: ");
    scanf(" %[^\n]", name);
    printf("Enter seat number (1-%d): ", temp->totalSeats);
    scanf("%d", &seatNo);
    seatNo--;

    if (seatNo < 0 || seatNo >= temp->totalSeats) {
        printf(" Invalid seat number.\n");
        return;
    }

    if (temp->seats[seatNo] == 1) {
        printf(" Seat already booked.\n");
        return;
    }

    temp->seats[seatNo] = 1;
    temp->bookedSeats++;

    struct Booking *newB = (struct Booking *)malloc(sizeof(struct Booking));
    strcpy(newB->userName, name);
    newB->movieId = id;
    newB->seatNo = seatNo + 1;
    newB->next = *bookings;
    *bookings = newB;

    printf("Ticket booked successfully!\n");
}

void cancelTicket(struct Movie *head, struct Booking **bookings) {
    char name[50];
    int movieId, seatNo;

    if (*bookings == NULL) {
        printf("\nNo bookings available to cancel.\n");
        return;
    }

    printf("Enter your name: ");
    scanf(" %[^\n]", name);
    printf("Enter movie ID: ");
    scanf("%d", &movieId);
    printf("Enter seat number: ");
    scanf("%d", &seatNo);

    struct Booking *curr = *bookings, *prev = NULL;
    while (curr != NULL) {
        if (strcmp(curr->userName, name) == 0 && curr->movieId == movieId && curr->seatNo == seatNo)
            break;
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Booking not found\n");
        return;
    }

    struct Movie *m = head;
    while (m != NULL && m->id != movieId)
        m = m->next;

    if (m != NULL && seatNo - 1 < m->totalSeats && seatNo > 0) {
        m->seats[seatNo - 1] = 0;
        m->bookedSeats--;
    }

    if (prev == NULL)
        *bookings = curr->next;
    else
        prev->next = curr->next;

    free(curr);
    printf(" Ticket cancelled !\n");
}

void viewBookings(struct Booking *bookings) {
    if (bookings == NULL) {
        printf("\nNo bookings available\n");
        return;
    }

    printf("\n All Bookings :\n");
    while (bookings != NULL) {
        printf("User: %s | Movie ID: %d | Seat: %d\n",
               bookings->userName, bookings->movieId, bookings->seatNo);
        bookings = bookings->next;
    }
}

void adminMenu(struct Movie **head) {
    char password[20];
    printf("\nEnter admin password: ");
    scanf(" %[^\n]", password);

    if (strcmp(password, "1234") != 0) {
        printf("Incorrect password!\n");
        return;
    }

    int choice;
    while (1) {
        printf("\n ADMIN MENU: \n");
        printf("1. Add Movie\n");
        printf("2. View Movies\n");
        printf("3. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                addMovie(head); 
                break;
            case 2: 
                displayMovies(*head); 
                break;
            case 3: 
                return;
            default: 
                printf("Invalid choice!\n");
        }
    }
}

void userMenu(struct Movie *movies, struct Booking **bookings) {
    int choice;
    while (1) {
        printf("\n USER MENU: \n");
        printf("1. View Movies\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. View All Bookings\n");
        printf("5. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                displayMovies(movies); 
                break;
            case 2: 
                bookTicket(movies, bookings); 
                break;
            case 3: 
                cancelTicket(movies, bookings); 
                break;
            case 4: 
                viewBookings(*bookings); 
                break;
            case 5: 
                return;
            default: 
                printf("Invalid choice!\n");
        }
    }
}

int main() {
    struct Movie *movieList = NULL;
    struct Booking *bookingList = NULL;
    int choice;

    while (1) {
        printf("\n( MOVIE TICKET SYSTEM )\n");
        printf("1. Admin Login\n");
        printf("2. User Menu\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                adminMenu(&movieList);
                break;
            case 2: 
                userMenu(movieList, &bookingList); 
                break;
            case 3:    
                printf("\nExit!\n"); 
                exit(0);
            default: 
                printf("Invalid choice!\n");
        }
    }

    return 0;
}