/* cflags: @divpad */
#include "common.h"
typedef struct Type001F1480 {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u32 f8;
} Type001F1480;

typedef char Type001F1480_size_check[sizeof(Type001F1480) == 12 ? 1 : -1];
typedef char Type001F1480_alignment_check[__alignof__(Type001F1480) == 4 ? 1 : -1];

extern Type001F1480 D_001F1400[];
extern s32 func_0045DA70(s16, s16, u32, s32);
extern s32 func_0045E2D8(s16, s16, u32, s32);

typedef struct {
    u8 pad00[0x24];
    u32 flags;
    u8 pad28[0x14];
    u8 *moby;
} PalMobyHitRecord;

extern PalMobyHitRecord D_0023EF40[];

u8 *func_00474DD0(u8 *moby, s32 mask, s32 preserve);

extern s32 D_0021E6F4, D_0021E6F8;
extern u32 D_0021DA70;
extern void func_004771B0(u8 *, u8 *);
extern s32 func_00453508(u16 *);
extern s32 func_004534D0(s32 *);
extern u8 *func_0053CC58(s32);
extern s32 func_L01_006652B8(void);
extern void func_00476F88(u8 *, s32, s32, void *);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_00473A88(void *, u8, s32);

/* Apply the pending hit and clear its record index. */
s32 func_L02_004C3650(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    s32 changed;
    func_004771B0(moby, NULL);
    func_00453508((u16 *)(vars + 0x7A));
    func_004534D0((s32 *)(vars + 0xF0));
    if (moby[0x2C] == 0xFF || (&D_0023EF40[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = func_00474DD0(moby, 0x1800, 0);
    }
    if (hit != NULL) {
        changed = 0;
        if (*(u16 *)(hit + 0x2A) == 0x2052) {
            s32 i = 0;
            u8 *p = func_0053CC58(i);
            f32 total = 0.0f;
            f32 ratio, amount, health;
            while (i < func_L01_006652B8()) {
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
            *(s16 *)(vars + 0x7A) = 10;
            changed = 1;
        } else if (D_0021E6F4 == 0 && D_0021E6F8 == 0 && !*(s32 *)(vars + 0xF0)) {
            if (D_0021DA70 - D_001F1400[0x721].f4 > 2700) {
                D_001F1400[0x721].f4 = 0;
            }
            func_0045DA70(0x32D6, 0x721, 1800, 2);
            *(f32 *)(vars + 0x50) -= (s32)*(f32 *)(hit + 0x2C);
            *(s32 *)(vars + 0xF0) = 10;
            changed = 1;
        }
        if (changed) {
            func_00476F88(moby, 1, 0, NULL);
            func_004E1F90(0, 0, moby);
        }
        if (*(f32 *)(vars + 0x50) <= 0.0f) {
            func_00473A88(moby, 2, -1);
        }
    }
    moby[0x2C] = 0xFF;
    return 1;
}
