#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 full;
    u8 locked;
    u8 closed;
} Room;

/* Returns the image that shows why a room cannot be entered; 0 when it can. */
s32 arena_menu_get_entry_icon_level(Room *room, s32 busy) {
    if (room->full) {
        return 0x754B;
    }
    if (busy) {
        return 0x756E;
    }
    if (!room->closed) {
        return room->locked ? 0x754A : 0;
    }
    return 0x7546;
}
