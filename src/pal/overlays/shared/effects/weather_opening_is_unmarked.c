/* cflags: @ee29 -O2 -G8 */
#include "pal/object_data.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x4E];
    u8 flag;
    u8 pad4F[0x15];
    f32 value;
} ObjectFields;

extern PalObject *weather_controller_moby;
extern u8 weather_opening_sides[];

/* Returns 1 when the current manager object's flag at pvar+0x4E is set, else 0 (also 0 without
   an object). The flag is probably whether the view is indoors. */
s32 weather_is_inside(void) {
    if (weather_controller_moby != NULL) {
        ObjectFields *fields = (ObjectFields *)weather_controller_moby->data;
        return fields->flag != 0;
    }
    return 0;
}

f32 weather_get_level(void) {
    if (weather_controller_moby != NULL) {
        ObjectFields *fields = (ObjectFields *)weather_controller_moby->data;
        return fields->value;
    }
    return 1.0f;
}

/* Returns whether the entry for index is unmarked; 0 when there is no manager object. */
s32 weather_opening_is_unmarked(s32 index) {
    if (weather_controller_moby != NULL) {
        return weather_opening_sides[index] == 0;
    }
    return 0;
}
