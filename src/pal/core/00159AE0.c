#include "common.h"

/* Calls func_00159A00 with (word 8, 2, src), (word 0, 1, src) and (word 0x10, 5, src) of 24-byte entries at D_001C20C0 + 0xC430 (first by arg0, then by arg0 folded to 0..19, 0 from 40 up) and after each call copies words from src into D_001CEC70, D_001CF8D8 and D_001CFB78 up to the next table. */

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Entry18;

typedef struct {
    u8 pad0[0xC430];
    Entry18 entries[1];
} BigC20C0;

extern BigC20C0 D_001C20C0;
extern s32 D_001CEC70[];
extern s32 D_001CF8D8[];
extern s32 D_001CFB78[];
extern s32 D_001D2268[];

extern void func_00159A00(s32 arg0, s32 arg1, s32 arg2);

static inline void copy_words(s32 *src, s32 *dst, s32 *end) {
    while (dst != end) {
        *dst++ = *src++;
    }
}

void func_00159AE0(s32 arg0, s32 *src) {
    s32 idx;

    idx = arg0;
    if (idx >= 40) {
        idx = 0;
    } else if (idx >= 20) {
        idx -= 20;
    }
    func_00159A00(D_001C20C0.entries[arg0].f8, 2, (s32)src);
    copy_words(src, D_001CEC70, D_001CF8D8);
    func_00159A00(D_001C20C0.entries[idx].f0, 1, (s32)src);
    copy_words(src, D_001CF8D8, D_001CFB78);
    func_00159A00(D_001C20C0.entries[idx].f10, 5, (s32)src);
    copy_words(src, D_001CFB78, D_001D2268);
}
