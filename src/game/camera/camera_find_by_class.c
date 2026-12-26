#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int camera_object_slots_short[];

/* Finds an entry in `camera_object_slots_short` by searching for a halfword value at offset 0x86. */
void *camera_find_by_class(int arg0, int arg1) {
    unsigned char *ptr;
    int i;

    ptr = (unsigned char *)&camera_object_slots_short + arg0 * 0x2100;
    for (i = 0; i < 0x30; i++) {
        if (*(short *)(ptr + 0x86) == arg1) {
            return ptr;
        }
        ptr += 0xB0;
    }
    return 0;
}
