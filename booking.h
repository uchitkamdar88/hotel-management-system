#ifndef BOOKING_H
#define BOOKING_H

#define BOOKING_DATA_PATH "data/bookings.dat"

typedef struct {
    int booking_id;
    int room_id;
    int customer_id;
    char check_in[15];
    char check_out[15];
} Booking;

void bookRoom();
void checkout();
void viewAllBookings(); // New: For administrative tracking
int isBookingIdUnique(int id); // New: Reliability check

#endif