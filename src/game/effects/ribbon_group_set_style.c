#include "common.h"
#include "names/game.h"

typedef struct {
    u8 unknown0[0xA4];
    s32 count;
} RibbonGroup;

typedef struct {
    u8 unknown0[0x10];
    u8 *entries[0];
} Entries;

/* Sets the style byte of every ribbon in a group: clears it on all points when clearFirst is
   nonzero, else sets it on the first point and clears the rest. */
void ribbon_group_set_style(void *unused, RibbonGroup *group, const void *clearFirst, s32 style)
{
    s32 i;
    s32 j;
    u8 *points;

    for (i = 0; i < group->count; i++) {
        points = ((Entries *)group)->entries[i];
        if (clearFirst != 0) {
            for (j = 0; j < points[0xA]; j++) {
                points[9 + j * 0x40] = 0;
            }
        } else {
            points[9] = style;
            for (j = 1; j < points[0xA]; j++) {
                points[9 + j * 0x40] = 0;
            }
        }
    }
}
