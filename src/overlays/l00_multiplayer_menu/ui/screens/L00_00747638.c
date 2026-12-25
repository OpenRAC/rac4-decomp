#include "common.h"
#include "vu0.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x19C];
    s32 f19C;
    u8 pad1A0[8];
    u32 flags;
    u8 pad1AC[0x5C0 - 0x1AC];
} PlayerSlot;

typedef struct {
    u8 pad000[0x264];
    s32 pad[4];
    s32 skin[4];
    s32 choice[4];
} MpJoinSlots;

extern PlayerSlot main_pad[];

typedef struct {
    vu0_q *points;
} PointList;

extern vu0_q D_004EC4B0[];
PointList D_00221284 = { D_004EC4B0 };
extern s32 func_L00_00747860(const u8 *, u32);
extern void func_L00_00717CC8(s32, s32, s32, f32, f32, f32);

/* Fills the join slots: slot 0 takes pad 0, and each other empty slot takes a free pad that
   presses the join button, then shows that slot's preview at its fixed position. */
void func_L00_00747638(MpJoinSlots *menu)
{
    u32 i;
    s32 j;

    if (~menu->pad[0] == 0) {
        if (main_pad[0].f19C == 6) {
            menu->pad[0] = 0;
        }
    }
    for (i = 1; i < 4; i++) {
        if (~menu->pad[i] == 0) {
            for (j = 1; j < 8; j++) {
                if (func_L00_00747860((const u8 *)menu, j) == 0 && (main_pad[j].flags & 0x80)) {
                    s32 a, b;
                    vu0_q position;

                    menu->pad[i] = j;
                    a = menu->skin[i];
                    b = menu->choice[i];
                    position = D_00221284.points[i];
                    func_L00_00717CC8(i, a, b, vec_x(position), vec_y(position), vec_z(position));
                }
            }
        }
    }
}
