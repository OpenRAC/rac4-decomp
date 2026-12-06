#include "common.h"

extern s32 func_L00_006F3958(void *);
extern void func_L01_005244B0(s32 arg0);
extern s32 D_222990;
extern s32 D_3660F8[];

// Count the objects in the slot table D_3660F8 by state; when the counts differ, mark the owner of arg0 busy.
void func_L01_005241D8(s32 arg0) {
    u8 *obj;
    u8 *owner;
    s32 i;
    s32 s3;
    s32 s4;
    s32 t;
    const s32 a = 0x94, b = 0x99;

    owner = *(u8 **)(D_222990 + arg0 * 0x20 + 0x1C);
    s4 = 0;
    s3 = 0;
    for (i = 0; obj = (u8 *)D_3660F8[i], i < 10; i++) {
        if (obj != 0) {
            if (*(s16 *)(obj + 0x420) == 0) {
                if (*(f32 *)(obj + 0x2E20) <= 0.0f || (t = *(s32 *)(obj + 0x25CC), t == 0x39) || t == 0x68 || t == 0x6A || t == 0x76 || t == 0x7A || t == 0x7B || t == 0x7E || t == 0x7F || t == a || t == b || func_L00_006F3958(obj) != 0 || obj[0x433] != 0) {
                    s3++;
                }
            }
            s4++;
        }
    }
    if (s3 != s4) {
        func_L01_005244B0(arg0);
        owner[0x106] = 0;
        owner[0x105] = 1;
    }
}
