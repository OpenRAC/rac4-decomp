/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 1/412 (1 words differ).
 * First differing word at +0x104.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EFEBA8__pal nonmatching/pal/net/func_01EFEBA8.c --diff
 */
#include "common.h"

typedef struct {
    char _p0[0x3C];
    char *(*f3C)(void *);
} Vtbl;

typedef struct {
    char _p0[0xB0];
    Vtbl *fB0;
    s32 fB4;
} Type1;

extern s32 func_0011A8A0(const char *, const char *);
extern char *func_0011A9EC(char *, char *);
extern void func_01F0C090(char *, s32);
extern char D_0019D9E8[];
extern char D_0019DA58[];

typedef struct {
    Type1 *slots[64];
    char name[128];
    s32 count;
} Group;
typedef struct {
    char pad[0xb0];
    s32 used;
    char rest[0x22c];
    Group groups[64];
} Data;
typedef struct {
    s32 header;
    Data data;
} Registry;

void func_01EFEBA8__pal(Registry *r, Type1 *obj) {
    char *name;
    s32 i, j;
    if (!obj)
        func_01F0C090(D_0019D9E8, 199);
    name = obj->fB0->f3C(obj);
    if (!name)
        func_01F0C090(D_0019D9E8, 202);
    for (i = 0; i < 64; ++i) {
        if (!func_0011A8A0(name, r->data.groups[i].name)) {
            for (j = 0; j < 64; ++j) {
                if (!r->data.groups[i].slots[j]) {
                    r->data.groups[i].slots[j] = obj;
                    ++r->data.groups[i].count;
                    goto done;
                }
            }
            func_01F0C090(D_0019D9E8, 222);
        } else if (!func_0011A8A0(r->data.groups[i].name, D_0019DA58)) {
            func_0011A9EC(r->data.groups[i].name, name);
            r->data.groups[i].slots[0] = obj;
            ++r->data.groups[i].count;
            ++r->data.used;
            goto done;
        }
    }
    func_01F0C090(D_0019D9E8, 238);
done:
    return;
}
