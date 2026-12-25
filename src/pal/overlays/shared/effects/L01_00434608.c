/* cflags: -mno-split-addresses */
#include "pal/object_data.h"
#include "pal/render_context.h"
#include "names/pal/level_01.h"

extern void func_00453180(PalDrawContext *context, void *records, s32 value);

/* Submit the draw records for an object with an active status and data. */
void func_L01_00434608(PalObject *object)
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
            func_00453180(&draw_camera, data + 0x40, *(s32 *)(data + 0x10));
        }
    }
}
