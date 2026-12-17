/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

typedef struct { vu0_q pad, pos; } Object;
typedef struct { u8 pad[0x2EFC]; vu0_q *pos; } Player;
typedef struct { u8 pad[0x14]; s32 count; } State;
extern State D_00172160;
extern Object *D_L01_0039D230[];
extern s32 func_L01_0047ED50(s32);
extern void func_L01_0047ECC8(s32);
extern s32 func_L01_0047EDC8(s32);
extern int func_0047BDC0(vu0_q, f32, f32 *);
extern Player *func_00510BE8(s32);
extern void func_L01_00440830(Object *);

void func_L01_0047EEF8(void) {
    s32 i, j;
    vu0_q d;
    vu0_q scratch[1];
    for (i = 0; i < 25; i++) {
        if (func_L01_0047ED50(i))
            func_L01_0047ECC8(i);
        if (func_L01_0047EDC8(i))
            continue;
        if (func_0047BDC0(vu0_set_w(D_L01_0039D230[i]->pos, vu0_w_const(0x3F00)), 40.0f, NULL) > 0) {
            j = 0;
            if (D_00172160.count > 0) {
                do {
                    d = vu0_sub_xyz(*func_00510BE8(j)->pos, D_L01_0039D230[i]->pos);
                    d = vu0_mul(d, d);
                    scratch[0] = vu0_reduce_scheduled_xyz(d, vu0_ones());
                } while (++j < D_00172160.count);
            }
            func_L01_00440830(D_L01_0039D230[i]);
        }
    }
}
