/* cflags: -ffast-math */
#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern float D_00222BFC;

void func_L01_004B3C50(void);
void func_L01_004B2E50(void *arg0);
void func_L01_005A8A28(void *arg0);
void func_00473A88(void *arg0, s32 state, s32 type);

void func_L01_004B2D40(u8 *arg0)
{
    float offset = 10.0f;
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    float f;

    *(s16 *)(vars + 0x67E) = -1;
    vars[0x682] = 0;
    vars[0x683] = 0;
    vars[0x485] = 0;
    vars[0x687] = 0;
    *(s32 *)(vars + 0x674) = 0;
    /* The do/while keeps the D_00222BFC load after the subtraction, as in retail. */
    do {
        f = *(float *)(arg0 + 0x18) - offset;
    } while (0);
    *(float *)(vars + 0x228) = MIN(D_00222BFC, f);
    func_L01_004B3C50();
    func_L01_004B2E50(arg0);
    func_L01_005A8A28(arg0);
    func_00473A88(arg0, 3, 3);
}
