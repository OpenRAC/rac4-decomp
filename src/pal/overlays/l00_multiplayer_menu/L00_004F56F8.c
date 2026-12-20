/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004B93F8. */
#include "common.h"

typedef struct S {
      u8 pad0[0x10];
      void *f10;
} S;

extern s32 D_L00_00498D88;
extern S D_L00_00498CF8[];
extern void *D_L00_00498D8C;
extern s32 D_L00_00498D7C;
extern s32 D_L00_00498D80;
extern char D_L00_00466090[];
extern void func_L00_004F8128(void *);
extern void func_L00_005004A8(void *);
extern void func_L00_004FF1C8(void);
extern void func_L00_005667C8(s32);
extern void func_00126BB0(s32);
extern s32 func_L00_0050CA78(void);

s32 func_L00_004F56F8(void) {
    u32 i;
    u32 j;
    char *p;

    if (D_L00_00498D88 != 0) {
        for (i = 0; i < 6; i++) {
            if (D_L00_00498CF8[i].f10 != 0) {
                func_L00_004F8128(D_L00_00498CF8[i].f10);
                D_L00_00498CF8[i].f10 = 0;
            }
        }
        if (D_L00_00498D8C != 0) {
            func_L00_005004A8(D_L00_00498D8C);
            D_L00_00498D8C = 0;
        }
        func_L00_004FF1C8();
    }
    func_L00_005667C8(D_L00_00498D7C);
    D_L00_00498D7C = -1;
    func_00126BB0(D_L00_00498D80);
    D_L00_00498D80 = -1;
    p = D_L00_00466090;
    for (j = 0; j < 0x200; j++) {
        p[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    return 0;
}
