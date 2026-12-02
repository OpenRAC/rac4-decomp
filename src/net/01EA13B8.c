/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern void func_01EA0B68(void *, u32);
extern s32 func_01EA0CB0(s32 *arg0, void **arg1);
extern s32 func_01EA47E8(s32 *table, u32 index);
extern void func_01EA8C38(u8 *out, s64 value);
extern void *D_00167F30[];
extern void *D_00167F38[];
typedef struct { s64 v; } __attribute__((packed)) U64U;

/* Updates the entry arg0 at index arg1: runs its callbacks and returns 0, or 0x17 for a bad index or object. */
s32 func_01EA13B8(void *arg0, u32 arg1) {
    s32 s3;
    void *s5;
    void **s0;
    s32 blk0[4];
    s64 sp10[2];
    s32 blk20[8];
    u16 sp40;
    s32 sp44;
    s32 sp48;
    s32 sp4C;
    u32 v1;
    s32 cnt;
    s32 ret;
    s32 k;
    s32 v;

    if (arg1 >= 0x100U) {
        return 0x17;
    }
    if (arg0 == NULL) {
        return 0x17;
    }
    {
        s3 = func_01EA47E8((s32 *)arg0, arg1);
        s5 = *(void **)((u8 *)arg0 + 0x400);
        if (s3 == 0) {
            cnt = *(s32 *)((u8 *)arg0 + 0x45C);
            if (cnt != 0) {
                cnt -= 1;
                *(s32 *)((u8 *)arg0 + 0x45C) = cnt;
                if (cnt == 0) {
                    sp44 = 0;
                    func_01EA0CB0(&sp44, (void **)arg0);
                    v1 = *(u32 *)((u8 *)arg0 + 0x450);
                    if (!(v1 & 1) && *(s32 *)((u8 *)arg0 + 0x4A8) == 0) {
                        *(u32 *)((u8 *)arg0 + 0x450) = v1 | 1;
                        *(s32 *)((u8 *)arg0 + 0x4A8) = 1;
                        if (*(void **)((u8 *)arg0 + 0x448) != NULL) {
                            func_0011A518(blk0, 0, 0x10);
                            k = *(s32 *)((u8 *)arg0 + 0x450);
                            blk0[3] = *(s32 *)((u8 *)arg0 + 0x44C);
                            blk0[1] = k;
                            blk0[0] = (s32)arg0;
                            blk0[2] = 0;
                            ((void (*)(void *))*(s32 *)((u8 *)arg0 + 0x448))(blk0);
                        }
                    }
                    s0 = D_00167F30;
                    if (s0[0] != NULL && ((s32 (*)(void *))*(void **)((u8 *)s0[0] + 0x18))(arg0) != 0 &&
                        *(s32 *)((u8 *)arg0 + 0x468) != 2) {
                        v = sp44;
                        goto tail;
                    }
                }
            }
        } else if (*(s32 *)((u8 *)s3 + 0x20) != 0) {
            if (D_00167F38[0] != NULL) {
                ((void (*)(void *, u32))*(void **)((u8 *)D_00167F38[0] + 0x8))(arg0, arg1);
            }
            if (*(s32 *)((u8 *)s5 + 0x20) != 0 && *(void **)((u8 *)arg0 + 0x440) != NULL) {
                func_01EA8C38((u8 *)&sp10[0], ((U64U *)s3)->v);
                func_0011A518(blk20, 0, 0x18);
                k = *(s32 *)((u8 *)s3 + 0xC);
                blk20[2] = (s32)&sp10[0];
                blk20[5] = *(s32 *)((u8 *)arg0 + 0x444);
                blk20[3] = k;
                blk20[0] = (s32)arg0;
                blk20[1] = arg1;
                ((void (*)(void *))*(s32 *)((u8 *)arg0 + 0x440))(blk20);
            }
            func_01EA0B68(arg0, arg1);
            s0 = D_00167F30;
            if (s0[0] != NULL && ((s32 (*)(void *))*(void **)((u8 *)s0[0] + 0x18))(arg0) != 0) {
                sp48 = 0;
                func_01EA0CB0(&sp48, (void **)arg0);
                ((void (*)(void *, u16 *))*(void **)((u8 *)s0[0] + 0x24))(arg0, &sp40);
                if (sp48 == 1 && *(s32 *)((u8 *)arg0 + 0x45C) == 0 && sp40 == 0xFFFE) {
                    ((void (*)(void *, s32))*(void **)((u8 *)s0[0] + 0xC))(arg0, *(s32 *)((u8 *)arg0 + 0x404));
                }
            }
        } else {
            cnt = *(s32 *)((u8 *)arg0 + 0x45C);
            if (cnt != 0) {
                cnt -= 1;
                *(s32 *)((u8 *)arg0 + 0x45C) = cnt;
                if (cnt == 0) {
                    sp4C = 0;
                    func_01EA0CB0(&sp4C, (void **)arg0);
                    v1 = *(u32 *)((u8 *)arg0 + 0x450);
                    if (!(v1 & 1) && *(s32 *)((u8 *)arg0 + 0x4A8) == 0) {
                        *(u32 *)((u8 *)arg0 + 0x450) = v1 | 1;
                        *(s32 *)((u8 *)arg0 + 0x4A8) = 1;
                        if (*(void **)((u8 *)arg0 + 0x448) != NULL) {
                            func_0011A518(blk0, 0, 0x10);
                            k = *(s32 *)((u8 *)arg0 + 0x450);
                            blk0[3] = *(s32 *)((u8 *)arg0 + 0x44C);
                            blk0[1] = k;
                            blk0[0] = (s32)arg0;
                            blk0[2] = 0;
                            ((void (*)(void *))*(s32 *)((u8 *)arg0 + 0x448))(blk0);
                        }
                    }
                    s0 = D_00167F30;
                    if (s0[0] != NULL && ((s32 (*)(void *))*(void **)((u8 *)s0[0] + 0x18))(arg0) != 0 &&
                        *(s32 *)((u8 *)arg0 + 0x468) != 2) {
                        v = sp4C;
tail:
                        if (v == 1) {
                            ((void (*)(void *, s32))*(void **)((u8 *)s0[0] + 0xC))(arg0, *(s32 *)((u8 *)arg0 + 0x404));
                        }
                    }
                }
            }
        }
        if (*(s32 *)((u8 *)s5 + 0xC) == 3) {
            ((void (*)(void *, s32, s32, s32))*(void **)((u8 *)D_00167F38[0] + 0x94))(arg0, 0, 0, 0);
        }
    }
    return 0;
}
