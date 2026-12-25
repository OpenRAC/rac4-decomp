/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/resident_data.h"
extern s32 func_L00_00597628(s32, s32, u32, u32);
extern s32 func_L00_00598D18(s32);
extern s32 current_level;
struct Type1 {
    u8 f0[0x70];
    s32 f70;
    u8 f74[0x10];
    s16 f84;
};
extern struct Type1 scripted_scene[];
extern u8 *D_00343E78[];
#define ID(p) (*(s16 *)((p) + 0xbc))
#define FLAGS(p) (*(u16 *)((p) + 0x74))
/* Set class-specific scene flags and clear the ten player state bytes. */
void func_L00_0059A318(void) {
    s32 i;

    u8 *moby;
    i = 0;
    if (scripted_scene[0].f84 > 0) {

        do {
            moby = ((u8 **)((u8 *)scripted_scene + 0x1f0))[i];
            if (moby) {
                if (ID(moby) == 0x216a || ID(moby) == 0x2691 ||
                    (ID(moby) == 0x2429 && current_level == 0x2574) || ID(moby) == 0x20fd ||
                    ID(moby) == 0x2703 || ID(moby) == 0x2505)
                    func_L00_00597628(i, 125, 0, 0);
                if (ID(moby) == 0x216a || ID(moby) == 0x2691)
                    FLAGS(((u8 **)((u8 *)scripted_scene + 0x1f0))[i]) |= 0x1000;
                if (ID(moby) == 10) {
                    u8 *flagged_moby = ((u8 **)((u8 *)scripted_scene + 0x1f0))[i];
                    if (scripted_scene[0].f70 == 2)
                        FLAGS(flagged_moby) |= 0x1000;
                    else
                        FLAGS(flagged_moby) |= 0x1002;
                    func_L00_00597628(i, 92, 0x80306629, 0x8058b856);
                }
                if (ID(moby) == 0x243d)
                    func_L00_00597628(i, 300, 0xc0808080, 0x80505050);
                if (ID(moby) == 0x247f || ID(moby) == 0x24d9 || ID(moby) == 0x24d5)
                    func_L00_00597628(i, 75, 0xffc0c0c0, 0xb0505050);
            }
            i++;
        } while (i < scripted_scene[0].f84);
    }
    func_L00_00598D18(0);
    {
        u8 **flagged_moby = D_00343E78;
        s32 records_left = 9;
        u8 *record = *flagged_moby;
        do {
            flagged_moby++;
            records_left--;
            if (record)
                (*(u8 **)(record + 0x2ef0))[0x31] = 0;
            record = *flagged_moby;
        } while (records_left >= 0);
    }
}
