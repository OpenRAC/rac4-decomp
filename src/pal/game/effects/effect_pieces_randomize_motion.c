/* cflags: -mvu0-use-vf0-vf3 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x2C];
    f32 low;
    f32 high;
    f32 min_speed;
    f32 max_speed;
} RibbonPointKind;
typedef struct {
    u8 pad0[9];
    u8 kind;
    u8 count;
    u8 finished;
    u8 padC[0x14];
    vu0_q handle;
    vu0_q turn;
} RibbonPoint;

extern RibbonPointKind D_003D03C8, D_003D0428;
RibbonPointKind *ribbon_style_table[3] = {0, &D_003D03C8, &D_003D0428};
extern s32 D_00222010[2];
extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);

/* Prepares the pieces of an effect: marks their kind, then gives each a speed and a random turn between the limits of its kind. */
void effect_pieces_randomize_motion(s32 unused, RibbonPoint *pieces, s32 count, RibbonPointKind *kind, s32 index) {
    RibbonPoint *piece = pieces;
    f32 low = 0.0f;
    f32 high = 0.0f;
    s32 left;

    if (kind) {
        s32 i;
        low = kind->low * 0.017453292f * 0.020000001f;
        high = kind->high * 0.017453292f * 0.020000001f;
        for (i = 0; i < count; i++) {
            pieces[i].kind = 0;
        }
    } else if (index) {
        s32 i;
        kind = ribbon_style_table[index];
        low = kind->low * 0.017453292f * 0.020000001f;
        high = kind->high * 0.017453292f * 0.020000001f;
        pieces[0].kind = index;
        for (i = 1; i < count; i++) {
            pieces[i].kind = 0;
        }
    }
    pieces->count = count;
    pieces->finished = 0;
    for (left = 0; left < count; left++, piece++) {
        vu0_q axis;
        f32 x, y;

        if (piece->kind) {
            kind = ribbon_style_table[piece->kind];
        }
        vector_random_in_shell(&piece->handle, kind->min_speed, kind->max_speed);
        x = rand_angle_pal();
        y = rand_angle_pal();
        axis = vector_from_angles_pal(D_00222010, 1.0f, x, y);
        piece->turn = vu0_axis_quat(axis, rand_range_pal(low, high) * 0.5f);
    }
}
