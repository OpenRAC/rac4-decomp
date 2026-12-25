/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x2C];
    u8 f2C;
    u8 pad2D[0x43];
    f32 f70;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

extern Record D_0023EF40[];
extern vu0_q D_002225D0;

extern u8 *moby_damage_get(Moby *, s32, s32);
extern vu0_q func_L01_0059EF68(Moby *, vu0_q, f32, f32, f32);
extern void func_L02_00550CF8(Moby *, vu0_q, vu0_q, s32, s32, s32, vu0_q, s32, f32, f32, f32, f32, f32);
extern void func_L00_005F08A0(Moby *);
extern void sound_play_moby(s32, s32, Moby *);
extern void moby_delete(Moby *);

/* Once the moby is hit, sets off a blast at each of its two sides and removes it.
 * position[0] is read before it is set, as on the disc: it is an argument of the call that sets it. */
void func_L02_004006B0(Moby *moby) {
    u8 *hit;

    if (moby->f2C == 0xFF || (D_0023EF40 + moby->f2C)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        vu0_q position[1];
        vu0_q *from = &D_002225D0;

        position[0] = func_L01_0059EF68(moby, position[0], moby->f70 * 6.0f, 0.0f, moby->f70 * -23.0f);
        func_L02_00550CF8(moby, position[0], *from, 0, 0, 0, *from, 8, 3.0f, moby->f70 * 1.5f,
                          1.0f, 1.0f, 2.0f);
        position[0] = func_L01_0059EF68(moby, position[0], -moby->f70 * 6.0f, 0.0f, moby->f70 * -23.0f);
        func_L02_00550CF8(moby, position[0], *from, 0, 0, 0, *from, 8, 3.0f, moby->f70 * 1.5f,
                          1.0f, 1.0f, 2.0f);
        func_L00_005F08A0(moby);
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
