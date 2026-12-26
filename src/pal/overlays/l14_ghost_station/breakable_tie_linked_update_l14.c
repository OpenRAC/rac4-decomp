/* cflags: @divpad -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Vars {
    s32 tie_group;
} Vars;
typedef struct Moby {
    char _p0[0xAC];
    Vars *pvars;
    char _pB0[0xE];
    u8 fBE;
    char _pBF;
    vu0_q basis[3];
} Moby;

extern vu0_q D_002226D0;
extern f32 rand_range_pal(f32, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void breakable_drop_bolts(Moby *);
extern void moby_spawn_copy(Moby *, s32, s32);
extern void func_L14_0055CEE0(Moby *, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void moby_delete_pal(Moby *);

// Destroys a moby that was hit: its burst, its pieces and its sound, then the moby itself. The speed that it works out for the pieces is not used.
void breakable_tie_linked_update_l14(Moby *moby) {
    if (moby->fBE & 4) {
        Vars *vars = moby->pvars;
        vu0_q velocity;
        s32 color, glow;

        velocity = vu0_resize_at(&moby->basis[1], rand_range_pal(9.75f, 16.25f) * 0.020000001f);
        moby_get_bangle_mask(moby, &color, &glow);
        moby_break_into_pieces(moby, color, D_002226D0, 1.0f, 2.0f, 1.0f, 2.0f, 0xFF, 0xB4, 0, 0, 20.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        breakable_drop_bolts(moby);
        moby_spawn_copy(moby, 0x26AF, 0);
        if (vars->tie_group != -1) {
            func_L14_0055CEE0(moby, vars->tie_group);
        }
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
    }
}
