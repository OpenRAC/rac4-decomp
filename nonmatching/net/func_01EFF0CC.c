/* Not matching yet: SIZE ours 404 / retail 384 (tools/try_func.py func_01EFF0CC --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x3C];
    void *(*f3C)(void *);
} Vtbl;

typedef struct {
    char _p0[0xC];
    void (*fC)(void *, s32, void *);
} Vtbl2;

extern s32 func_0011A8A0(const char *, const char *);
extern void **func_01EEE39C(void);
extern void func_01EFDCD4(void *arg0, s32 arg1);
extern void func_01F0C090(void *arg0, s32 arg1);
extern char D_0019D9E8[];
extern char D_0019DA48[];
extern char D_0019DA58[];

void func_01EFF0CC(u8 *arg0, u8 *arg1) {
    s32 i;
    s32 idx;
    s32 off;
    s32 q;
    s32 a1;
    u8 *entry;
    u8 *base;
    u8 *p;
    void **v;
    Vtbl *vt;
    char *name;

    idx = 0;
    i = 0;
    off = 0;
    entry = arg0 + 0x3E4;
    vt = *(Vtbl **)(arg1 + 0xB0);
    name = (char *)vt->f3C(arg1);

    for (i = 0; i < 0x40; i++) {
        if (func_0011A8A0((char *)entry, D_0019DA58) == 0) {
            return;
        }
        if (func_0011A8A0((char *)entry, name) != 0) {
            entry += 0x184;
            idx += 0x184;
            off += 0x61;
            continue;
        }
        base = arg0 + 4;
        idx = *(s32 *)(base + 0x460 + idx);
        if (idx > 0) {
            for (i = 0; i < idx; i++) {
                p = *(u8 **)(base + 0x2E0 + (off + i) * 4);
                if (p == NULL) {
                    func_01F0C090(D_0019D9E8, 0x17A);
                }
                q = *(s32 *)(p + 0xB8);
                if (p == arg1) {
                    if (q == 0) {
                        func_01EFDCD4(p, 1);
                        v = func_01EEE39C();
                        a1 = 2;
                    } else {
                        v = func_01EEE39C();
                        a1 = 6;
                    }
                    ((Vtbl2 *)v[0])->fC(v, a1, D_0019DA48);
                } else if (q != 0) {
                    func_01EFDCD4(p, 0);
                }
            }
        }
        return;
    }
}
