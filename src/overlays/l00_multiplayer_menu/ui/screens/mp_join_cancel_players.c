#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void mp_preview_model_remove(u32 arg0);
extern s32 main_pad_short[];

/* Clears the 0x294 flag and the 0x264 slot of each used entry whose 0x5C0-byte record has bit 0x10 in its 0x1A8 field. */
void mp_join_cancel_players(void *arg0)
{
    u8 *owner = (u8 *)arg0;
    s32 *slot = (s32 *)(owner + 0x264);
    u8 *flags = owner + 0x294;
    u8 *tbl = (u8 *)main_pad_short;
    s32 stride = 0x5C0;
    s32 none = -1;
    s32 v;
    u32 i = 0;

    do {
        v = slot[0];
        if (~v != 0 && i != 0 && (*(s32 *)(tbl + v * stride + 0x1A8) & 0x10)) {
            flags[i] = 0;
            slot[0] = none;
            mp_preview_model_remove(i);
            if (owner[0x299] != 0) {
                slot[8] = 0;
            }
        }
        i += 1;
        slot++;
    } while (i < 4);
}
