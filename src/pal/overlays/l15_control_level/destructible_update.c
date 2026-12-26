/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

extern PalEffectQuad zero_vector;
extern s32 moby_handle_hit(void *);
extern void moby_get_bangle_mask(u8 *, s32 *, s32 *);
extern void moby_break_into_pieces(u8 *, s32, PalEffectQuad, f32, f32, f32, f32, s32, s32, s32, s32,
                      f32, f32, f32, f32, s32, s32, s32, u8 *, s32);
extern void breakable_drop_bolts(u8 *);
extern s16 sound_play_moby_pal(s32, s32, u8 *);
extern void moby_delete_pal(u8 *);
extern void moby_update_tint(u8 *, s32);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);

/* Update the object or emit the two effects and retire it when its timer expires. */
void destructible_update(u8 *m)
{
    u8 *vars = *(u8 **)(m + 0xAC);
    s32 bits, unused;

    moby_handle_hit(m);
    if (*(f32 *)(vars + 0x50) <= 0.0f) {
        moby_get_bangle_mask(m, &bits, &unused);
        explosion_spawn(*(PalEffectQuad *)(m + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0,
                      *(f32 *)(m + 0x70) * 8.0f, 0.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      zero_vector);
        moby_break_into_pieces(m, bits, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0,
                      -1.0f, -1.0f, 1.0f, 1.0f, 0x23,
                      0, 3, NULL, 0);
        breakable_drop_bolts(m);
        sound_play_moby_pal(0, 0, m);
        moby_delete_pal(m);
    } else {
        moby_update_tint(m, 0);
        joint_layer_update(m, vars + 0xF0, 0, 0.0432f, 0.43200004f);
    }
}
