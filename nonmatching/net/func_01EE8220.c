/* Not matching yet: BYTES 35/440 (tools/try_func.py func_01EE8220 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern s32 func_0011AB04(u8 *);
extern char *func_0011AFC8(char *, char *, s32);
extern char *func_00122160(char *searchee, char *lookfor);
extern s32 func_01EE67DC(s32, char *, char *);
extern s32 func_01EE8090(s32, char *);
extern void *func_01EEDCD0(void *, const void *, s32);
extern char *func_01EF09DC(void *);
extern void *func_01F07640(s32);
extern s32 func_01F07648(s32, char *);
extern void func_01F0C090(const char *, s32);
extern u8 D_0019B460[];
extern char D_0019B500[];
extern char D_0019B508[];

void func_01EE8220(s32 arg0, s32 arg1) {
    char buf[0x220];
    char *out = buf + 0x110;
    void *s0;
    char *p;
    char *q;

    if (arg1 == 0) {
        func_01F0C090(D_0019B460, 0x78C);
    }
    s0 = func_01F07640(arg1);
    func_01EEDCD0(buf, s0, func_0011AB04(func_01F07640(arg1)) + 1);
    if (func_01EE8090(arg0, buf) != 0) {
        func_0011AFC8(out, buf, 0x101);
    } else {
        s0 = (void *)(arg0 + 0x3AD8);
        if (buf[0] != 0x2F) {
            func_0011A518(out, 0, 0x101);
            func_0011AFC8(out, func_01EF09DC(s0), 0x101);
            if (func_01EE67DC(arg0, out, buf) == 0) {
                func_01F0C090(D_0019B460, 0x7A1);
                return;
            }
        } else {
            func_0011A518(out, 0, 0x101);
            func_0011AFC8(out, func_01EF09DC(s0), 0x101);
            p = func_00122160(out, D_0019B500);
            q = func_00122160(p + 2, D_0019B508);
            if (q == 0) {
                func_01F0C090(D_0019B460, 0x7AD);
            }
            func_0011AFC8(q, buf, func_0011AB04((u8 *)buf));
        }
    }
    if (*(s32 *)(arg0 + 0x5B10) != 1) {
        func_01F0C090(D_0019B460, 0x7B3);
    }
    func_01F07648(arg1, out);
}
