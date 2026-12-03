/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE38EC(s32 *arg0);
extern s32 func_01EE3960(void *arg0);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern s32 func_01EE3A98(void *arg0);
extern s32 func_01EEE13C(void);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);
extern s32 func_01EF30EC(s32 arg0, s32 arg1, s32 *arg2);
extern u8 D_0019D010[];
extern u8 D_0019D018[];
extern u8 D_0019D028[];
extern u8 D_0019D030[];

/* Counts the named entries of the list at arg0, then fills two tables sized by that count; returns 1 when any entry was recorded. */
s32 func_01EF794C(u8 *arg0) {
    s32 s1;
    s32 s3;
    s32 s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_a0;
    s32 sp0;

    s3 = 0;
    s1 = func_01EE3960(*(void **)arg0);
    if (s1 != 0) {
        do {
            temp_v0 = func_01EE3A98((void *)s1);
            if (temp_v0 != 0) {
                if (func_0011A8A0((const char *)temp_v0, (const char *)D_0019D010) == 0) {
                    s3 += 1;
                }
            }
            s1 = func_01EE38EC((s32 *)s1);
        } while (s1 != 0);
    }
    *(s32 *)(arg0 + 0xC4) = s3;
    if (s3 <= 0) {
        return 0;
    }
    *(s32 *)(arg0 + 0xCC) = func_01EF04A4(func_01EEE13C(), *(s32 *)(arg0 + 0xC4) * 4, 0, 0x10F, (s32)D_0019D018);
    temp_v0_2 = func_01EF04A4(func_01EEE13C(), *(s32 *)(arg0 + 0xC4) * 4, 0, 0x110, (s32)D_0019D018);
    temp_a0 = *(s32 *)(arg0 + 0xCC);
    *(s32 *)(arg0 + 0xD0) = temp_v0_2;
    if (temp_a0 == 0 || temp_v0_2 == 0) {
        return 0;
    }
    s3 = 0;
    func_0011A518((void *)temp_a0, 0, *(s32 *)(arg0 + 0xC4) * 4);
    func_0011A518((void *)*(s32 *)(arg0 + 0xD0), 0, *(s32 *)(arg0 + 0xC4) * 4);
    s1 = func_01EE3960(*(void **)arg0);
    while (s1 != 0) {
        temp_v0 = func_01EE3A98((void *)s1);
        if (temp_v0 != 0) {
            if (func_0011A8A0((const char *)temp_v0, (const char *)D_0019D010) == 0) {
                s0 = s3 * 4;
                *(s32 *)(s0 + *(s32 *)(arg0 + 0xCC)) = s1;
                temp_v0 = func_01EE3A18((void *)s1, D_0019D028);
                s0 = s0 + *(s32 *)(arg0 + 0xD0);
                *(s32 *)s0 = temp_v0;
                sp0 = 0;
                func_01EF30EC(s1, (s32)D_0019D030, &sp0);
                if (sp0 != 0) {
                    *(s32 *)(arg0 + 0xC8) = s3;
                }
                s3 += 1;
            }
        }
        s1 = func_01EE38EC((s32 *)s1);
    }
    return s3 > 0;
}
