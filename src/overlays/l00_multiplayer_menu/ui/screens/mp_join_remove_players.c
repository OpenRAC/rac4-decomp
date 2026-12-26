#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void mp_preview_model_remove(s32 a0);
extern u8 main_pad_short[];

/* Releases the join slots 1 to 3 whose pad is disconnected: removes the preview and clears the
   ready flag and choices. */
void mp_join_remove_players(u8 *menu) {
    s32 *p = (s32 *)(menu + 0x268);
    u32 i = 1;
    u8 *ready = menu + 0x294;
    u8 *pads = (u8 *)main_pad_short;
    s32 stride = 0x5C0;
    do {
        s32 pad = p[0];
        if (~pad != 0 && *(s32 *)(pads + pad * stride + 0x19C) == 0) {
            mp_preview_model_remove(i);
            ready[i] = 0;
            p[0] = -1;
            p[4] = 0;
            if (menu[0x299] != 0) {
                p[8] = 0;
            }
        }
        i++;
        p++;
    } while (i < 4);
}
