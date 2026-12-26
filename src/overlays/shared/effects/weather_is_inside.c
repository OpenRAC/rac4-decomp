/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

/* Adapted to NTSC-U from the matched PAL function 003CD288 in
 * src/pal/overlays/shared/effects/weather_opening_is_unmarked.c at OpenRAC main 3181de05. */
typedef struct {
    u8 pad00[0x4E];
    u8 flag;
} ObjectFields;

typedef struct {
    u8 pad00[0xAC];
    ObjectFields *data;
} FlagObject;

extern FlagObject *weather_controller_moby;

/* Returns 1 when the current manager object's flag at pvar+0x4E is set, else 0 (also 0 without
   an object). The flag is probably whether the view is indoors. */
s32 weather_is_inside(void) {
    if (weather_controller_moby != NULL) {
        ObjectFields *fields = weather_controller_moby->data;
        return fields->flag != 0;
    }
    return 0;
}
