#include "common.h"

#include "vu0.h"
extern u8 *func_006658C0(s32);
extern s32 func_L01_0056C7E8();
extern s32 func_L01_0056F250(void *first, void *context, void *second, void *output, void *settings);
extern s32 func_L01_00572B30(u8 *arg0, u8 *arg1, f32 arg3, s32 arg2);
extern s32 func_L01_00573B80(void *o, f32 x, f32 y, f32 z);
extern u8 D_003B7478[];
extern u8 D_24AF80[];
extern u8 D_24B080[];

/* Looks up two records and runs the first check; on success it sets the vector-driven state at D_24B080. */
s32 func_L01_0056C5A0(u8 *arg0, s32 arg1, s32 arg2) {
    vu0_q buf;
    s32 temp_v0;
    u8 *temp_s1;

    if (arg0 == 0) {
        return 0;
    }
    if (arg1 == 0) {
        return 0;
    }
    if (arg2 == 0) {
        return 0;
    }
    if (*(s16 *)arg0 <= 0 && *(s32 *)(arg0 + 4) == -1) {
        return 0;
    }
    temp_s1 = func_006658C0(0);
    if (func_L01_0056F250((void *)*(s32 *)(temp_s1 + 0x2EF0), (void *)(arg2 + 0x2A0),
                          (void *)*(s32 *)(func_006658C0(0) + 0x2EF0), &buf, D_003B7478) != 0) {
        temp_v0 = func_L01_0056C7E8(buf, arg0, arg1, arg2);
        if (temp_v0 != 0) {
            func_L01_00573B80(D_24B080, vec_x(buf), vec_y(buf), 1.0f);
            func_L01_00572B30(D_24B080, D_24AF80, *(f32 *)(func_006658C0(0) + 0xA8), 0);
            return temp_v0;
        }
    }
    return 0;
}
