/* cflags: -O2 -G8 */
#include "common.h"

#include "pal/score_display.h"
#include "pal/player_slots.h"

extern Net *D_L00_0021E070;
extern s32 *D_0021DE2C;
u8 D_00220EF4 = 0;

extern void *func_0011A518(void *, s32, s32);
/* These two PAL wrappers forward their arguments to the score setters. */
extern void func_00497BF8__pal(s32);
extern void func_00497BD0__pal(s32, s32);
extern s32 func_00512748(u8 *);
extern void func_00496E78(s32, u32, s32);

/* Set the score limit and record one preference for each active player index. */
void func_005488C8(void)
{
    s32 i;
    s32 mask;

    if (D_00220EF4)
        return;
    D_00220EF4 = 1;
    mask = 0x40;
    if (D_L00_0021E070->x1A9) {
        mask = 0x200;
        if (D_L00_0021E070->x1A9 == 3) {
            if (D_0021E078->x1D) {
                func_00497BF8__pal((s8)D_0021E078->x1D * 30);
            } else if (D_0021E078->x22) {
                s32 counts[PAL_PLAYER_SLOT_COUNT];
                s32 factor;
                s32 largest = 1;
                s32 i;

                func_0011A518(counts, 0, sizeof(counts));
                for (i = 0; i < PAL_PLAYER_SLOT_COUNT; i++) {
                    if (D_L00_0021E070->x104[i] != 0xFF && D_003367B8[i]) {
                        s32 team = ((Pl *)D_003367B8[i])->x2F14;
                        if (++counts[team] > largest)
                            largest = counts[team];
                    }
                }
                factor = largest * 60;
                func_00497BF8__pal(((s8 *)D_0021E078)[0x18] * factor);
            } else {
                func_00497BF8__pal(((s8 *)D_0021E078)[0x18] * 60);
            }
        } else if (D_0021E078->x19) {
            func_00497BF8__pal((s8)D_0021E078->x19);
        } else if (D_0021E078->x1A) {
            func_00497BF8__pal((s8)D_0021E078->x1A);
        }
    }

    {
        s32 i;
        u8 seen[PAL_PLAYER_SLOT_COUNT];
        func_0011A518(seen, 0, sizeof(seen));
        for (i = 0; i < PAL_PLAYER_SLOT_COUNT; i++) {
            if (D_L00_0021E070->x104[i] != 0xFF && D_003367B8[i] &&
                !seen[func_00512748(D_003367B8[i])] && D_003367B8[i][0x266D]) {
                func_00497BD0__pal(func_00512748(D_003367B8[i]), D_003367B8[i][0x266D] != 0);
                seen[func_00512748(D_003367B8[i])] = 1;
            }
        }
        for (i = 0; i < PAL_PLAYER_SLOT_COUNT; i++) {
            if (D_L00_0021E070->x104[i] != 0xFF && D_003367B8[i] &&
                !seen[func_00512748(D_003367B8[i])]) {
                func_00497BD0__pal(func_00512748(D_003367B8[i]), D_003367B8[i][0x266D] != 0);
                seen[func_00512748(D_003367B8[i])] = 1;
            }
        }
    }
    for (i = 0; i < *D_0021DE2C; i++)
        func_00496E78(i, mask, 1);
}
