#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));
struct Counts { s32 first; u8 pad04[8]; s32 count; };
extern struct Counts current_zone_index;
extern int point_in_front_of_plane(void *, void *, void *);
extern unsigned char zone_boundary_planes[];

// Return whether the last matching entry of the table at `zone_boundary_planes` is the
// expected one (compared with the first word of `current_zone_index`).
s32 zone_point_is_in_current_zone(u128 value) {
    s32 found = 0;
    s32 i = current_zone_index.count - 1;
    while (i >= 0) {
        if (point_in_front_of_plane(&value, zone_boundary_planes + i * 0x10,
                zone_boundary_planes + i * 0x10 + 0x20) != 0) {
            found = i + 1;
            break;
        }
        i--;
    }
    return found == current_zone_index.first;
}
