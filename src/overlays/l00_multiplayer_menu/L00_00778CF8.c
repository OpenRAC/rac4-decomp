/* cflags: -mno-split-addresses */
#include "common.h"

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_00778C30(void *);
extern s32 func_L00_00777520(void *, void *, s32 *);
extern s32 func_L00_007777A8(void *, s32, s32, s32);
extern void func_L00_00778580(void *, s32, s32, s32);
extern s32 func_L00_007780F8(void *p);
extern s32 func_L00_00778C00(void *arg0);
extern s32 func_L00_00778FF0(void *unused, u8 *text, s32 *out1, s32 *out2);
extern s32 D_002233A4[];

// Poll the menu's request list: wait out the timed window, then send the entries through the helpers.
s32 func_L00_00778CF8(u8 *arg0, s32 *arg1) {
    s32 pk[35];
    u8 *obj;
    u8 *s2;
    u8 *ent;
    u8 *s3;
    s32 *tp;
    s32 t0;
    s32 i;
    s32 s4;
    s32 s5;
    s32 s6;
    s32 v1;
    s32 off;

    obj = (u8 *)D_002233A4[0];
    s5 = 1;
    obj[0] = 1;
    s2 = *(u8 **)(obj + 0x44);
    *(s32 *)(obj + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    t0 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    while (arg0[0x199] != 0 && s2[0x20] != 0 && arg0[0x15D] != 0) {
        func_0015A050();
        if ((s32)func_0012FEB0(func_0012E370(), 0x24000) - t0 >= 0x3A99) {
            s5 = 0;
            goto waited;
        }
    }
waited:
    if (s5 != 0) {
        s5 = func_L00_00778C00(arg0);
        if (s5 != 0) {
            s5 = func_L00_007780F8(arg0);
            if (s5 != 0) {
                t0 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
                while (arg0[0x199] != 0) {
                    func_0015A050();
                    if ((s32)func_0012FEB0(func_0012E370(), 0x24000) - t0 >= 0x3A99) {
                        s5 = 0;
                        break;
                    }
                }
                s6 = 0;
                if (s5 != 0) {
                    v1 = *(s32 *)(arg0 + 0x1AC);
                    s4 = 1;
                    s3 = NULL;
                    if (v1 >= 0) {
                        off = v1 * 0xC + 0x1B4;
                        s3 = arg0 + off;
                    }
                    if (s3 != NULL && *(s32 *)(s3 + 4) > 0) {
                        s5 = 0;
                        if (*(s32 *)(s3 + 4) > 0) {
                            for (i = 0; i < *(s32 *)(s3 + 4); i++) {
                                ent = (*(u8 ***)(s3 + 8))[i];
                                func_L00_00778FF0(arg0, ent + 0x40, &pk[32], &pk[33]);
                                if (pk[32] >= s4) {
                                    s4 = pk[32] + 1;
                                }
                                if (*(u16 *)(ent + 0x20) < 0xAE) {
                                    s5 = func_L00_007777A8(arg0, *(s32 *)(ent + 0x1C), 0, 0);
                                    break;
                                }
                            }
                        }
                        if (s5 == 0) {
                            s6 = s4;
                            s5 = 1;
                        }
                    } else {
                        s6 = 1;
                    }
                    if (s6 != 0) {
                        func_L00_00778580(pk, 6, s6, 0);
                        tp = (arg1 != NULL) ? arg1 : &pk[34];
                        if (func_L00_00777520(arg0, pk, tp) != 0 || *(s32 *)(arg0 + 0xDC) == -0x3CE) {
                            func_L00_007777A8(arg0, *tp, 0, 0);
                        }
                    }
                }
            }
        }
    }
    func_00778C30(arg0);
    obj[0] = 0;
    return s5;
}
