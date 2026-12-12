/* cflags: @divpad */
#include "common.h"
#include "pal/record_001F1480.h"
#include "pal/moby_hit_lookup.h"

extern s32 D_0021E8A4, D_0021E8A8;
extern u32 D_0021DAF0;
extern void func_00477AD0(u8 *, u8 *);
extern s32 func_00453D20(u16 *);
extern s32 func_00453CE8(s32 *);
extern u8 *func_0053CC58(s32);
extern s32 func_L02_006619D0(void);
extern void func_004778A8(u8 *, s32, s32, void *);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_00473A88(void *, u8, s32);

/* Apply the pending hit and clear its record index. */
s32 func_L02_004C5218(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    s32 changed;
    func_00477AD0(moby, NULL);
    func_00453D20((u16 *)(vars + 0x7A));
    func_00453CE8((s32 *)(vars + 0xF0));
    if (moby[0x2C] == 0xFF || (&D_002424C0[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = func_004756A8__pal(moby, 0x1800, 0);
    }
    if (hit != NULL) {
        changed = 0;
        if (*(u16 *)(hit + 0x2A) == 0x2052) {
            s32 i = 0;
            u8 *p = func_0053CC58(i);
            f32 total = 0.0f;
            f32 ratio, amount, health;
            while (i < func_L02_006619D0()) {
                if (p) {
                    u8 *obj = *(u8 **)(p + 0x2B0);
                    if (obj && *(s16 *)(obj + 0xBC) == 0x2038 &&
                        (*(s32 *)(p + 0x2B8) || *(s32 *)(p + 0x2BC))) {
                        u8 *data = *(u8 **)(obj + 0xAC);
                        total = (data[0x59] + data[0x5A]) * 6.0f;
                        goto found;
                    }
                }
                p = func_0053CC58(++i);
            }
        found:
            amount = (f32)(s32)*(f32 *)(hit + 0x2C);
            ratio = amount / total;
            health = *(f32 *)(vars + 0x50);
            if (ratio >= 0.8f) amount = health - health;
            else amount = health - ratio * *(s32 *)(vars + 0x54);
            *(f32 *)(vars + 0x50) = amount;
            *(s16 *)(vars + 0x7A) = 8;
            changed = 1;
        } else if (D_0021E8A4 == 0 && D_0021E8A8 == 0 && !*(s32 *)(vars + 0xF0)) {
            if (D_0021DAF0 - D_001F1480[0x721].f4 > 2250) {
                D_001F1480[0x721].f4 = 0;
            }
            func_0045E288(0x32D6, 0x721, 1500, 2);
            *(f32 *)(vars + 0x50) -= (s32)*(f32 *)(hit + 0x2C);
            *(s32 *)(vars + 0xF0) = 8;
            changed = 1;
        }
        if (changed) {
            func_004778A8(moby, 1, 0, NULL);
            func_004E1F90(0, 0, moby);
        }
        if (*(f32 *)(vars + 0x50) <= 0.0f) {
            func_00473A88(moby, 2, -1);
        }
    }
    moby[0x2C] = 0xFF;
    return 1;
}
