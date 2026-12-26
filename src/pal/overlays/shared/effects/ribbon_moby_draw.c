/* cflags: -mno-split-addresses */
#include "pal/object_data.h"
#include "pal/render_context.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern void ribbon_group_update_pulse(PalDrawContext *context, void *records, s32 value);

/* Submit the draw records for an object with an active status and data. */
void ribbon_moby_draw(PalObject *object)
{
    u8 kind;
    u8 *data;

    if (object != NULL) {
        kind = *((u8 *)object + 0x20);
        if (kind != 0xFE) {
            if (kind == 0xFD) {
                return;
            }
            data = (u8 *)object->data;
            if (data == NULL) {
                return;
            }
            ribbon_group_update_pulse(&draw_camera, data + 0x40, *(s32 *)(data + 0x10));
        }
    }
}
