#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4 __attribute__((aligned(16)));

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 fC;
    u8 f10[8][128];
} Type1;


extern Vec4 camera_position;
extern Type1 *D_00221420;
extern s32 occlusion_fallback_mode;
extern s32 D_0022142C;
extern u8 *D_00221430[2];
extern s32 current_view;
extern u8 occlusion_mask[128];
extern u8 D_0023AA00[][128];

extern u8 *occlusion_find_cell(s32, s32, s32);
extern u8 *occlusion_find_nearer_cell(s32, s32, s32, s32, s32, s32, f32);
extern void func_00453FE8(u8 *, u8 *, s32);
extern void func_00453E48(u8 *, s32);
extern void func_00454050(u8 *, u8 *, u8 *, s32);
extern void fill_words(u8 *, s32, s32);

/* Puts the visibility mask for the camera cell into the active mask. When the cell has none it
   either ORs together the masks of neighboring cells or falls back as the mode word says
   (pointed table, last cell, or everything visible). The top bit of the last byte is always set. */
void occlusion_update_from_camera(void) {
    Vec4 position = camera_position;
    s32 ix = position.x * 0.25f;
    s32 iy = position.y * 0.25f;
    s32 iz = position.z * 0.25f;
    u8 *mask;
    u8 *a;
    u8 *b;
    u8 *c;
    Type1 *p;
    u8 *e;
    s32 i;
    s32 j;
    s32 k;

    mask = occlusion_find_cell(ix, iy, iz);
    if (mask != 0) {
        D_0022142C = 0;
        func_00453FE8(occlusion_mask, mask, 0x80);
        D_00221430[current_view] = mask;
    } else {
        D_0022142C = 1;
        if (occlusion_fallback_mode == 0) {
            a = occlusion_find_nearer_cell(ix - 1, iy, iz, ix + 1, iy, iz, position.x * 0.25f - ix);
            b = occlusion_find_nearer_cell(ix, iy - 1, iz, ix, iy + 1, iz, position.y * 0.25f - iy);
            c = occlusion_find_nearer_cell(ix, iy, iz - 1, ix, iy, iz + 1, position.z * 0.25f - iz);
            if (a != 0 || b != 0 || c != 0) {
                func_00453E48(D_0023AA00[current_view], 0x80);
                if (a != 0) {
                    func_00454050(D_0023AA00[current_view], D_0023AA00[current_view], a, 0x80);
                }
                if (b != 0) {
                    func_00454050(D_0023AA00[current_view], D_0023AA00[current_view], b, 0x80);
                }
                if (c != 0) {
                    func_00454050(D_0023AA00[current_view], D_0023AA00[current_view], c, 0x80);
                }
                mask = D_0023AA00[current_view];
                D_00221430[current_view] = mask;
                func_00453FE8(occlusion_mask, mask, 0x80);
            }
        }
        if (mask == 0) {
            switch (occlusion_fallback_mode) {
            case 2:
                p = D_00221420;
                if (p != 0) {
                    i = position.x - p->x > 0.0f;
                    j = position.y - p->y > 0.0f;
                    k = position.z - p->z > 0.0f;
                    func_00453FE8(occlusion_mask, p->f10[k + j * 2 + i * 4], 0x80);
                    break;
                }
            case 0:
                e = D_00221430[current_view];
                if (e != 0) {
                    func_00453FE8(occlusion_mask, e, 0x80);
                    break;
                }
            case 1:
                fill_words(occlusion_mask, -1, 0x80);
                break;
            case 3:
            case 4:
                e = D_00221430[current_view];
                if (e != 0) {
                    func_00453FE8(occlusion_mask, e, 0x80);
                } else {
                    fill_words(occlusion_mask, -1, 0x80);
                }
                break;
            }
        }
    }
    occlusion_mask[0x7F] |= 0x80;
}
