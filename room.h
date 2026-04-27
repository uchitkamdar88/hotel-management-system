#ifndef ROOM_H
#define ROOM_H

#define MAX_TYPE_LEN 20
#define ROOM_DATA_PATH "data/rooms.dat"

typedef struct {
    int room_id;
    char type[MAX_TYPE_LEN];
    int price;
    int isAvailable;
} Room;

void addRoom();
void viewRooms();
int checkRoomAvailable(int room_id);
void updateRoomAvailability(int room_id, int status);
int isIdUnique(int room_id);

#endif