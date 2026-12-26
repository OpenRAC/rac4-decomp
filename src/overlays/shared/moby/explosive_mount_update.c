/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

extern void attached_child_spawn_class_2083(u8 *);
extern s32 sound_play_moby(s32, s32, void *);
extern void sound_stop_moby_voices(void *, s32);
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                      f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                      s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                      PalEffectQuad);
extern void moby_delete(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern PalEffectQuad zero_vector;

static __inline__ u8 differs(f32 a, f32 b) {
    if (a == b) return 0; return 1;
}

/* Keeps the parent moby at this one's position while it matches, and bursts it when flagged. */
void explosive_mount_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (moby[0x20] == 0) {
        attached_child_spawn_class_2083(moby);
    }
    if (moby[0x20] == 1) {
        if (differs(*(f32 *)(*(u8 **)(vars + 0x60) + 0x18), *(f32 *)(moby + 0x18))) {
            if (*(s16 *)(moby + 0x6E) == -1) {
                *(s16 *)(moby + 0x6E) = sound_play_moby(1, 4, moby);
            }
        } else {
            *(s16 *)(moby + 0x6E) = -1;
            sound_stop_moby_voices(moby, 1);
        }
        *(PalEffectQuad *)(*(u8 **)(vars + 0x60) + 0x10) = *(PalEffectQuad *)(moby + 0x10);
        if (moby[0xBE] & 4) {
            explosion_spawn(vu0_add_z(*(vu0_q *)(moby + 0x10), vu0_const_x(0x3F800000)),
                          0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, zero_vector);
            moby_delete(*(u8 **)(vars + 0x60));
            *(s32 *)(vars + 0x60) = 0;
            *(s16 *)(moby + 0x6E) = -1;
            sound_stop_moby_voices(moby, 1);
            sound_play_moby(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
    }
}
