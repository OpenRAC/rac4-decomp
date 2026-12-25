/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

extern s32 func_L02_004C35C8(u8 *);
extern s32 func_L02_004C3650(u8 *);
extern void func_L01_005A0228(u8 *, void *, s32, s32, f32);
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                      f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                      s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                      PalEffectQuad);
extern void func_0047B6A8(u8 *, s32, PalEffectQuad, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_delete(u8 *);
extern PalEffectQuad D_L02_002225D0;

/* State 1 runs the pulse on the target; state 2 bursts the effects. */
void func_L02_004C33E8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    func_L02_004C35C8(moby);
    func_L02_004C3650(moby);
    switch (*(u8 *)(moby + 0x20)) {
    case 1:
        func_L01_005A0228(moby, vars + 0xF4, 0x803F3F3F, 0x80AFAFAF, 0.104719765f);
        break;
    case 2:
        explosion_spawn(vu0_add_z(*(vu0_q *)(moby + 0x10), vu0_const_x(0x3F800000)),
                      0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 1, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_L02_002225D0);
        func_0047B6A8(moby, 0xF, D_L02_002225D0, 1, 0x23, 0xFF, 0xB4, 0, -1.0f, 3.0f, 7.5f, 5.0f, 12.0f, -1.0f, -1.0f, 0);
        sound_play_moby(1, 0, moby);
        moby_delete(moby);
        break;
    }
}
