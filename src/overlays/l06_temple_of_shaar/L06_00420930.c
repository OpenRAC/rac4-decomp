#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 pad31[1];
    s16 f32;
    u8 pad34[0x3C];
    f32 f70;
} Moby;

extern s32 D_00222450;
extern void moby_delete(Moby *);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_L00_005F08A0(Moby *);
extern vu0_q func_L01_0059EF68(Moby *, vu0_q, f32, f32, f32);
extern void func_L06_00420510(Moby *);

/* Blows the object up: sends its parts flying, throws sparks and removes it. place is read before it is set, as on the
 * disc: whatever is left in its slot goes to func_L01_0059EF68. */
void func_L06_00420930(Moby *moby) {
    vu0_q place[1];

    moby->f30 = 0x20;
    moby->f32 = 0x20;
    place[0] = func_L01_0059EF68(moby, place[0], moby->f70 * 0.0f, moby->f70 * 7.0f, moby->f70 * 22.0f);
    func_L06_00420510(moby);
    func_0047B320(moby, 0xE, *(vu0_q *)&D_00222450, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
    func_L00_005F08A0(moby);
    sound_play_moby(0, 0, moby);
    moby_delete(moby);
}
