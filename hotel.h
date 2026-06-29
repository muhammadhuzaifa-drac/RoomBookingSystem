#ifndef HOTEL_H
#define HOTEL_H

#define FLOORS 5
#define ROOMS_PER_FLOOR 10

typedef struct {
    int room_number;     // e.g., 101, 102...
    int is_booked;       // 1 = booked, 0 = available
    char guest_name[50];
    char booking_date[20];
} Room;

typedef struct {
    Room rooms[FLOORS][ROOMS_PER_FLOOR];
} Hotel;

// Function declarations
void initialize_hotel(Hotel *hotel);
void display_all_rooms(const Hotel *hotel);
void book_random_room(Hotel *hotel);
void book_specific_room(Hotel *hotel);
void cancel_booking(Hotel *hotel);
void search_room_status(const Hotel *hotel);
void view_booked_rooms(const Hotel *hotel);
int save_to_file(const Hotel *hotel, const char *filename);
int load_from_file(Hotel *hotel, const char *filename);
void show_statistics(const Hotel *hotel);

#endif // HOTEL_H
