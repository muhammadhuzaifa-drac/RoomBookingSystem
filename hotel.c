#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hotel.h"

// Safe input helper
static void get_string_input(char *buffer, int max_len) {
    if (fgets(buffer, max_len, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            // Clear standard input stream buffer if input exceeded max_len
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
    }
}

// Sequential scan helper to find room and map to matrix coordinates
static int find_room_by_number(const Hotel *hotel, int room_number, int *out_floor, int *out_room) {
    for (int f = 0; f < FLOORS; f++) {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
            if (hotel->rooms[f][r].room_number == room_number) {
                *out_floor = f;
                *out_room = r;
                return 1;
            }
        }
    }
    return 0;
}

void initialize_hotel(Hotel *hotel) {
    for (int f = 0; f < FLOORS; f++) {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
            hotel->rooms[f][r].room_number = (f + 1) * 100 + (r + 1);
            hotel->rooms[f][r].is_booked = 0;
            hotel->rooms[f][r].guest_name[0] = '\0';
            hotel->rooms[f][r].booking_date[0] = '\0';
        }
    }
}

void display_all_rooms(const Hotel *hotel) {
    printf("\n=================== HOTEL ROOM MAP ===================\n");
    printf("  [.] = Available    [X] = Booked\n\n");
    for (int f = FLOORS - 1; f >= 0; f--) {
        printf("Floor %d: ", f + 1);
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
            if (hotel->rooms[f][r].is_booked) {
                printf("[%d:X] ", hotel->rooms[f][r].room_number);
            } else {
                printf("[%d:.] ", hotel->rooms[f][r].room_number);
            }
        }
        printf("\n");
    }
    printf("======================================================\n");
}

void book_random_room(Hotel *hotel) {
    int attempts = 0;
    int floor = -1;
    int room = -1;
    
    // First check if the hotel is completely booked
    int fully_booked = 1;
    for (int f = 0; f < FLOORS; f++) {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
            if (!hotel->rooms[f][r].is_booked) {
                fully_booked = 0;
                break;
            }
        }
        if (!fully_booked) break;
    }
    
    if (fully_booked) {
        printf("\n[ERROR] Hotel is completely full! Cannot book a room.\n");
        return;
    }
    
    // Try random booking attempts
    while (attempts < 100) {
        int f = rand() % FLOORS;
        int r = rand() % ROOMS_PER_FLOOR;
        
        if (!hotel->rooms[f][r].is_booked) {
            floor = f;
            room = r;
            break;
        }
        attempts++;
    }
    
    // Fallback: If 100 random attempts failed, search sequentially for the first open spot
    if (floor == -1) {
        for (int f = 0; f < FLOORS; f++) {
            for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
                if (!hotel->rooms[f][r].is_booked) {
                    floor = f;
                    room = r;
                    break;
                }
            }
            if (floor != -1) break;
        }
    }
    
    if (floor != -1 && room != -1) {
        Room *r_ptr = &hotel->rooms[floor][room];
        printf("\nRandomly selected Room: %d\n", r_ptr->room_number);
        
        printf("Enter Guest Name: ");
        get_string_input(r_ptr->guest_name, sizeof(r_ptr->guest_name));
        
        printf("Enter Booking Date (YYYY-MM-DD): ");
        get_string_input(r_ptr->booking_date, sizeof(r_ptr->booking_date));
        
        r_ptr->is_booked = 1;
        printf("\n[SUCCESS] Room %d successfully booked for %s!\n", r_ptr->room_number, r_ptr->guest_name);
    } else {
        printf("\n[ERROR] No available rooms found!\n");
    }
}

void book_specific_room(Hotel *hotel) {
    int room_number;
    printf("\nEnter Room Number (e.g., 101 to 510): ");
    if (scanf("%d", &room_number) != 1) {
        printf("\n[ERROR] Invalid input format!\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Clear trailing newline
    
    int floor, room;
    if (!find_room_by_number(hotel, room_number, &floor, &room)) {
        printf("\n[ERROR] Room %d does not exist!\n", room_number);
        return;
    }
    
    Room *r_ptr = &hotel->rooms[floor][room];
    if (r_ptr->is_booked) {
        printf("\n[ERROR] Room %d is already booked by %s!\n", room_number, r_ptr->guest_name);
        return;
    }
    
    printf("Enter Guest Name: ");
    get_string_input(r_ptr->guest_name, sizeof(r_ptr->guest_name));
    
    printf("Enter Booking Date (YYYY-MM-DD): ");
    get_string_input(r_ptr->booking_date, sizeof(r_ptr->booking_date));
    
    r_ptr->is_booked = 1;
    printf("\n[SUCCESS] Room %d successfully booked for %s!\n", room_number, r_ptr->guest_name);
}

void cancel_booking(Hotel *hotel) {
    int room_number;
    printf("\nEnter Room Number to cancel booking: ");
    if (scanf("%d", &room_number) != 1) {
        printf("\n[ERROR] Invalid input format!\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Clear trailing newline
    
    int floor, room;
    if (!find_room_by_number(hotel, room_number, &floor, &room)) {
        printf("\n[ERROR] Room %d does not exist!\n", room_number);
        return;
    }
    
    Room *r_ptr = &hotel->rooms[floor][room];
    if (!r_ptr->is_booked) {
        printf("\n[WARNING] Room %d is already available (not booked).\n", room_number);
        return;
    }
    
    printf("Confirm cancellation for room %d (booked by %s) [y/n]: ", room_number, r_ptr->guest_name);
    char confirm[10];
    get_string_input(confirm, sizeof(confirm));
    if (confirm[0] == 'y' || confirm[0] == 'Y') {
        r_ptr->is_booked = 0;
        r_ptr->guest_name[0] = '\0';
        r_ptr->booking_date[0] = '\0';
        printf("\n[SUCCESS] Booking for Room %d has been canceled.\n", room_number);
    } else {
        printf("\n[INFO] Cancellation aborted.\n");
    }
}

void search_room_status(const Hotel *hotel) {
    int room_number;
    printf("\nEnter Room Number to search: ");
    if (scanf("%d", &room_number) != 1) {
        printf("\n[ERROR] Invalid input format!\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Clear trailing newline
    
    int floor, room;
    if (!find_room_by_number(hotel, room_number, &floor, &room)) {
        printf("\n[ERROR] Room %d does not exist!\n", room_number);
        return;
    }
    
    const Room *r_ptr = &hotel->rooms[floor][room];
    printf("\n================ ROOM STATUS ================\n");
    printf("Room Number:  %d\n", r_ptr->room_number);
    printf("Floor:        %d\n", floor + 1);
    if (r_ptr->is_booked) {
        printf("Status:       [BOOKED]\n");
        printf("Guest Name:   %s\n", r_ptr->guest_name);
        printf("Booking Date: %s\n", r_ptr->booking_date);
    } else {
        printf("Status:       [AVAILABLE]\n");
    }
    printf("=============================================\n");
}

void view_booked_rooms(const Hotel *hotel) {
    int count = 0;
    printf("\n======================= BOOKED ROOMS LIST =======================\n");
    printf("%-10s %-30s %-15s\n", "Room", "Guest Name", "Booking Date");
    printf("-----------------------------------------------------------------\n");
    for (int f = 0; f < FLOORS; f++) {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
            if (hotel->rooms[f][r].is_booked) {
                printf("%-10d %-30s %-15s\n", 
                       hotel->rooms[f][r].room_number, 
                       hotel->rooms[f][r].guest_name, 
                       hotel->rooms[f][r].booking_date);
                count++;
            }
        }
    }
    if (count == 0) {
        printf("No rooms are currently booked.\n");
    } else {
        printf("-----------------------------------------------------------------\n");
        printf("Total Booked: %d rooms\n", count);
    }
    printf("=================================================================\n");
}

int save_to_file(const Hotel *hotel, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return 0;
    }
    
    for (int f = 0; f < FLOORS; f++) {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
            const Room *rm = &hotel->rooms[f][r];
            const char *name = (strlen(rm->guest_name) > 0) ? rm->guest_name : "-";
            const char *date = (strlen(rm->booking_date) > 0) ? rm->booking_date : "-";
            fprintf(file, "%d|%d|%s|%s\n", rm->room_number, rm->is_booked, name, date);
        }
    }
    
    fclose(file);
    return 1;
}

int load_from_file(Hotel *hotel, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }
    
    char line[150];
    int f = 0, r = 0;
    
    // Clear and initialize standard layout first
    initialize_hotel(hotel);
    
    while (fgets(line, sizeof(line), file) != NULL && f < FLOORS) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        
        char *token_room = strtok(line, "|");
        char *token_booked = strtok(NULL, "|");
        char *token_name = strtok(NULL, "|");
        char *token_date = strtok(NULL, "|");
        
        if (token_room && token_booked && token_name && token_date) {
            int room_number = atoi(token_room);
            int is_booked = atoi(token_booked);
            
            hotel->rooms[f][r].room_number = room_number;
            hotel->rooms[f][r].is_booked = is_booked;
            
            if (strcmp(token_name, "-") != 0) {
                strncpy(hotel->rooms[f][r].guest_name, token_name, sizeof(hotel->rooms[f][r].guest_name) - 1);
                hotel->rooms[f][r].guest_name[sizeof(hotel->rooms[f][r].guest_name) - 1] = '\0';
            } else {
                hotel->rooms[f][r].guest_name[0] = '\0';
            }
            
            if (strcmp(token_date, "-") != 0) {
                strncpy(hotel->rooms[f][r].booking_date, token_date, sizeof(hotel->rooms[f][r].booking_date) - 1);
                hotel->rooms[f][r].booking_date[sizeof(hotel->rooms[f][r].booking_date) - 1] = '\0';
            } else {
                hotel->rooms[f][r].booking_date[0] = '\0';
            }
            
            r++;
            if (r >= ROOMS_PER_FLOOR) {
                r = 0;
                f++;
            }
        }
    }
    
    fclose(file);
    return 1;
}

void show_statistics(const Hotel *hotel) {
    int total_rooms = FLOORS * ROOMS_PER_FLOOR;
    int total_booked = 0;
    int floor_booked[FLOORS] = {0};
    
    for (int f = 0; f < FLOORS; f++) {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
            if (hotel->rooms[f][r].is_booked) {
                total_booked++;
                floor_booked[f]++;
            }
        }
    }
    
    double occupancy_rate = ((double)total_booked / total_rooms) * 100.0;
    
    int max_booked_floor = 0;
    int max_booked_count = floor_booked[0];
    int tie = 0;
    
    for (int f = 1; f < FLOORS; f++) {
        if (floor_booked[f] > max_booked_count) {
            max_booked_count = floor_booked[f];
            max_booked_floor = f;
            tie = 0;
        } else if (floor_booked[f] == max_booked_count && max_booked_count > 0) {
            tie = 1;
        }
    }
    
    printf("\n=================== HOTEL STATISTICS ===================\n");
    printf("Total Capacity:          %d Rooms\n", total_rooms);
    printf("Booked Rooms:            %d\n", total_booked);
    printf("Available Rooms:         %d\n", total_rooms - total_booked);
    printf("Total Occupancy Rate:    %.2f%%\n", occupancy_rate);
    
    printf("\nOccupancy details by Floor:\n");
    for (int f = 0; f < FLOORS; f++) {
        double floor_rate = ((double)floor_booked[f] / ROOMS_PER_FLOOR) * 100.0;
        printf("  Floor %d: %d/%d booked (%.2f%%)\n", f + 1, floor_booked[f], ROOMS_PER_FLOOR, floor_rate);
    }
    
    if (max_booked_count > 0) {
        if (tie) {
            printf("\nMost Booked Floor:       Multiple floors tied at %d rooms booked\n", max_booked_count);
        } else {
            printf("\nMost Booked Floor:       Floor %d (%d/%d rooms booked)\n", max_booked_floor + 1, max_booked_count, ROOMS_PER_FLOOR);
        }
    } else {
        printf("\nMost Booked Floor:       N/A (No bookings have been made yet)\n");
    }
    printf("========================================================\n");
}
