#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x19C];
    s32 f19C;
    u8 pad1A0[8];
    u32 flags;
    u8 pad1AC[0x5C0 - 0x1AC];
} PlayerSlot;

typedef struct {
    u8 pad000[0x264];
    s32 slot[4];
    s32 first[4];
    s32 second[4];
} Picker;

extern PlayerSlot D_001EE600[];

typedef struct {
    vu0_q *points;
} PointList;

extern vu0_q D_004EC4B0[];
PointList D_00221284 = { D_004EC4B0 };
extern s32 func_L00_00747860(const u8 *, u32);
extern void func_L00_00717CC8(s32, s32, s32, f32, f32, f32);

/* Give each empty slot the first free player that asks to join. */
void func_L00_00747638(Picker *p)
{
    u32 i;
    s32 j;

    if (~p->slot[0] == 0) {
        if (D_001EE600[0].f19C == 6) {
            p->slot[0] = 0;
        }
    }
    for (i = 1; i < 4; i++) {
        if (~p->slot[i] == 0) {
            for (j = 1; j < 8; j++) {
                if (func_L00_00747860((const u8 *)p, j) == 0 && (D_001EE600[j].flags & 0x80)) {
                    s32 a, b;
                    vu0_q pos;

                    p->slot[i] = j;
                    a = p->first[i];
                    b = p->second[i];
                    pos = D_00221284.points[i];
                    func_L00_00717CC8(i, a, b, vec_x(pos), vec_y(pos), vec_z(pos));
                }
            }
        }
    }
}
