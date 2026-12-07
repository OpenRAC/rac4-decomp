/* cflags: @ee296 -Os -G0 -fno-strength-reduce -fno-strict-aliasing */
#include "common.h"

extern s32 func_0011AE00(char *, char *, s32);
extern s8 *func_00122090(s8 *arg0);
extern void *func_01EEDCD0(void *, const void *, s32);

typedef struct {
    u64 v;
} __attribute__((packed)) U64P;

/* Finds the first of 8 entries whose name matches, copies its 8-byte id out and clears its flag. */
s32 func_01F0833C(char *arg0, const void *arg1, U64P *arg2) {
    s8 buf[0x40];
    s32 i;
    s32 off;
    s32 found;
    char *p;
    char *e;
    s32 *flag;

    found = 0;
    i = 0;
    off = 0;
    p = arg0;
    func_01EEDCD0(buf, arg1, 0x41);
    buf[0x3F] = 0;
    func_00122090(buf);
    do {
        e = (char *)((s32)off + (s32)arg0);
        flag = (s32 *)(e + 0x88);
        off += 0x8C;
        if (*flag >= 0) {
            if (func_0011AE00(p, (char *)buf, 0x80) == 0) {
                *arg2 = *(U64P *)(p + 0x80);
                found = 1;
                *flag = 0;
            }
        }
        i++;
        p += 0x8C;
    } while (i < 8 && found == 0);
    return found;
}
