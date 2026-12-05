/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_0011AB04(u8 *);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_L00_0051C910(s32);
extern s32 func_L00_0051C9C8(s32);
extern s32 func_L00_0051CA88(s32 arg0);
extern s32 D_004AD108[];
extern s32 D_004AD110[];

typedef struct {
    s32 f0[3];
    s32 fC;
    u8 *f10;
} Type1;

// Writes the varint-coded record at arg2 into arg0, at most arg1 bytes, and returns the count written.
s32 func_L00_00515AA0(s8 *arg0, s32 arg1, Type1 *arg2) {
    u8 buf[0x30];
    s32 n;
    s32 i = 0;
    s32 written = 0;
    s32 count;
    s32 kind;
    s64 val;
    u8 *data;
    void *p;

    if (arg1 <= 0) {
        return 0;
    }
    if (arg2 == NULL || arg2->f10 == NULL) {
        arg0[0] = 0;
        return 0;
    }
    kind = func_L00_0051CA88(arg2);
    if (kind == 0) {
        count = arg2->fC;
        data = arg2->f10;
        i = 0;
        val = 0;
        while (i < arg2->fC) {
            val |= data[i] & 0x7F;
            if (!(data[i] & 0x80)) {
                break;
            }
            val <<= 7;
            i++;
        }
        i++;
        n = (s32) func_0012FEB0(val, 0x28);
        if (n > 2) {
            n = 2;
        }
        val -= n * 0x28;
        func_0011D920(buf, D_004AD108, n, val);
        n = func_0011AB04(buf);
        func_0011AFC8(arg0, buf, arg1);
        arg1 -= n;
        arg0 += n;
        written += n;
        val = 0;
        for (; i < count; i++) {
            val |= data[i] & 0x7F;
            if (!(data[i] & 0x80)) {
                func_0011D920(buf, D_004AD110, val);
                n = func_0011AB04(buf);
                if (arg1 > 0) {
                    func_0011AFC8(arg0, buf, arg1);
                }
                arg1 -= n;
                arg0 += n;
                written += n;
                val = 0;
            }
            val <<= 7;
        }
    } else {
        p = (void *) func_L00_0051C9C8(kind);
        if (p == NULL) {
            p = (void *) func_L00_0051C910(kind);
        }
        func_0011AFC8(arg0, p, arg1);
        written = func_0011AB04(p);
    }
    arg0[arg1 - 1] = 0;
    return written;
}
