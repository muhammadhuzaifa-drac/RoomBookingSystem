#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "hotel.h"

int main() {
    // Seed the random number generator
    srand((unsigned int)time(NULL));

    Hotel hotel;
    initialize_hotel(&hotel);

    const char *data_filename = "bookings.txt";
    int choice;

    do {
        printf("\n=== Room Booking System ===\n");
        printf("1. View All Rooms Status\n");
        printf("2. Book a Room Randomly\n");
        printf("3. Book a Specific Room\n");
        printf("4. Cancel Booking\n");
        printf("5. Search Room Status\n");
        printf("6. View Booked Rooms\n");
        printf("7. Save Bookings to File\n");
        printf("8. Load Bookings from File\n");
        printf("9. Show Statistics\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\n[ERROR] Invalid menu option. Please select a valid number.\n");
            // Clear input buffer
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            choice = -1; // Force loop to continue
            continue;
        }
        
        // Clear trailing newline from stdin to prevent issues with fgets/scanf in menu routing
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1:
                display_all_rooms(&hotel);
                break;
            case 2:
                book_random_room(&hotel);
                break;
            case 3:
                book_specific_room(&hotel);
                break;
            case 4:
                cancel_booking(&hotel);
                break;
            case 5:
                search_room_status(&hotel);
                break;
            case 6:
                view_booked_rooms(&hotel);
                break;
            case 7:
                if (save_to_file(&hotel, data_filename)) {
                    printf("\n[SUCCESS] Bookings saved to '%s' successfully.\n", data_filename);
                } else {
                    printf("\n[ERROR] Failed to save bookings to '%s'!\n", data_filename);
                }
                break;
            case 8:
                if (load_from_file(&hotel, data_filename)) {
                    printf("\n[SUCCESS] Bookings loaded from '%s' successfully.\n", data_filename);
                } else {
                    printf("\n[ERROR] Failed to load bookings from '%s' (file may not exist).\n", data_filename);
                }
                break;
            case 9:
                show_statistics(&hotel);
                break;
            case 0:
                printf("\nExiting the Room Booking System. Thank you!\n");
                break;
            default:
                printf("\n[ERROR] Invalid option. Please choose a number between 0 and 9.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}
