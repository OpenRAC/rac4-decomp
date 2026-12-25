/* cflags: -mvu0-use-vf0-vf3 -G16 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x2C];
    f32 low;
    f32 high;
    f32 f34;
    f32 f38;
} Kind;
typedef struct {
    u8 pad0[9];
    u8 kind;
    u8 count;
    u8 fB;
    u8 padC[0x14];
    vu0_q f20;
    vu0_q turn;
} Piece;

extern Kind D_003D03C8, D_003D0428;
Kind *D_0021ECD8[3] = {0, &D_003D03C8, &D_003D0428};
extern s32 D_00222010[2];
extern f32 func_00472F70(void);
extern f32 func_00472EB8(f32, f32);
extern void func_00472FB8(vu0_q *, f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

/* Prepares the pieces of an effect: marks their kind, then gives each a speed and a random turn between the limits of its kind. */
void func_00451A90(s32 unused, Piece *pieces, s32 count, Kind *kind, s32 index) {
    Piece *piece = pieces;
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
        kind = D_0021ECD8[index];
        low = kind->low * 0.017453292f * 0.020000001f;
        high = kind->high * 0.017453292f * 0.020000001f;
        pieces[0].kind = index;
        for (i = 1; i < count; i++) {
            pieces[i].kind = 0;
        }
    }
    pieces->count = count;
    pieces->fB = 0;
    for (left = 0; left < count; left++, piece++) {
        vu0_q axis;
        f32 x, y;

        if (piece->kind) {
            kind = D_0021ECD8[piece->kind];
        }
        func_00472FB8(&piece->f20, kind->f34, kind->f38);
        x = func_00472F70();
        y = func_00472F70();
        axis = func_004FF8C0(D_00222010, 1.0f, x, y);
        piece->turn = vu0_axis_quat(axis, func_00472EB8(low, high) * 0.5f);
    }
}
