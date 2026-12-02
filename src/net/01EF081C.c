/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011AB04(u8 *);
extern s32 func_01EE8090(s32 arg0, char *arg1);
extern void func_01EEDCD0(char *dst, char *src, u32 size);
extern s32 func_01EEE12C(void);
extern s32 func_01EF0794(s32 arg0, const void *arg1);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019C588[];

typedef struct {
    char e[32][0x101];
    s32 n;
} Type1;

// Appends the 0x101-byte name arg1 to the 32-entry history at arg0, shifting out the oldest when full.
void func_01EF081C(Type1 *arg0, char *arg1) {
    s32 i;
    char *p;
    char *q;

    if (arg1 == 0 || (u32)func_0011AB04((u8 *)arg1) > 0x100) {
        func_01F0C090(D_0019C588, 0x3A);
    }
    if (arg0->n != 0 && func_01EF0794((s32)arg0, arg1) != 0) {
        return;
    }
    if (func_01EE8090(*(s32 *)(func_01EEE12C() + 0xA4), arg1) == 0) {
        func_01F0C090(D_0019C588, 0x57);
    }
    if (arg0->n >= 0x20) {
        if (arg0->n != 0x20) {
            func_01F0C090(D_0019C588, 0x5D);
        }
        arg0->n--;
        p = (char *)arg0;
        i = 0x1E;
        do {
            q = p + 0x101;
            i--;
            func_01EEDCD0(p, q, 0x101);
            p = q;
        } while (i >= 0);
    }
    func_01EEDCD0(arg0->e[arg0->n], arg1, 0x101);
    arg0->n++;
}
