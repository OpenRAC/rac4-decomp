#include "common.h"

extern void *func_L00_005C8EB8(void *);
extern s32 func_L01_0056D6F8(const u8 *list, const void *item, s32 *out_index);
extern int func_L01_0056D748(int *arg0, void *arg1, int arg2);
extern s32 func_L01_0056E8E0(void *arg0, u8 *arg1, void *arg2, f32 arg3);
extern s32 func_L01_0056E9D0(void *arg0, void *arg1);
extern void func_L01_0056BF60(void);
typedef struct { f32 f0; void *f4; void *f8; void *fC; void *f10; } Type1;
extern Type1 D_24AD00[];
extern s32 D_0021DDB8;

/* Drops stale entries from one owner's node list, then queues the nearest pending one. */
void func_L01_0056A0F8(u8 *arg0, void *arg1, u8 *arg2) {
    u8 *var_s1;
    u8 *temp_a1;
    u8 *temp_s0;

    var_s1 = arg2;
    if (var_s1 != 0) {
        do {
            if (*(s32 *)(var_s1 + 8) != 0) {
                if (*(u8 **)(var_s1 + 0x14) != 0) {
                    temp_s0 = func_L00_005C8EB8(*(u8 **)(var_s1 + 0x14));
                    temp_a1 = *(u8 **)(var_s1 + 0x14);
                    if (temp_a1 == 0 || temp_a1[0x20] == 0xFE || temp_a1[0x20] == 0xFD ||
                        func_L01_0056D6F8(arg0 + 0xD0, temp_a1, 0) == 0 ||
                        temp_s0 == 0 || temp_s0[0x21] == 2) {
                        func_L01_0056E9D0(var_s1, *(u8 **)(var_s1 + 0x14));
                    }
                    if (*(u8 **)(var_s1 + 0x14) != 0 && ((D_0021DDB8 - *(s32 *)(var_s1 + 0x24)) & 0xF) != 0) {
                        goto next;
                    }
                }
                D_24AD00->f0 = 0;
                D_24AD00->fC = arg0;
                D_24AD00->f8 = var_s1;
                D_24AD00->f4 = 0;
                D_24AD00->f10 = arg1;
                if (func_L01_0056D748((int *)(arg0 + 0xD0), (void *)func_L01_0056BF60, (int)D_24AD00) != 0
                    && D_24AD00->f4 != 0) {
                    temp_a1 = *(u8 **)(var_s1 + 0x14);
                    if (temp_a1 != 0) {
                        if (D_24AD00->f0 <= *(f32 *)(var_s1 + 0x18) * 1.5f) {
                            goto next;
                        }
                        func_L01_0056E9D0(var_s1, temp_a1);
                    }
                    temp_s0 = func_L00_005C8EB8(D_24AD00->f4);
                    if (temp_s0 != 0 && *(void **)(temp_s0 + 0x1C) != 0) {
                        func_L01_0056E9D0(*(void **)(temp_s0 + 4), D_24AD00->f4);
                    }
                    func_L01_0056E8E0(arg0, var_s1, D_24AD00->f4, D_24AD00->f0);
                }
            }
next:
            var_s1 = *(u8 **)(var_s1 + 0x1C);
        } while (var_s1 != 0);
    }
}
