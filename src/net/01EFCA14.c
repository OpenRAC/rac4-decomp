/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern void **func_01EFF990(void);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019D4A0[];
extern u8 D_0019D718[];

// Searches the 256-slot list arg2 for an entry that matches arg1 through the table from func_01EFF990; returns the entry or NULL.
void *func_01EFCA14(s32 arg0, void *arg1, void **arg2) {
    void **tbl;
    void **list;
    void **p;
    void *ent;
    void *fn;
    void *r;
    s32 key;
    s32 name;
    s32 i;

    if (arg1 == 0) {
        func_01F0C090(D_0019D4A0, 0x311);
    }
    if (arg2 == 0) {
        func_01F0C090(D_0019D4A0, 0x312);
    }
    tbl = func_01EFF990();
    r = ((void *(*)(void **, void *))((s32 *)*tbl)[6])(tbl, arg1);
    if (r == 0) {
        return r;
    }
    key = func_01EE3A18(arg1, D_0019D718);
    if (key == 0) {
        func_01F0C090(D_0019D4A0, 0x31F);
    }
    i = 0;
    list = arg2;
    p = arg2;
    do {
        ent = *p;
        p++;
        if (ent != 0) {
            fn = *(void **)((u8 *)ent + 0xB0);
            fn = *(void **)((u8 *)fn + 0x3C);
            name = ((s32 (*)(void *))fn)(ent);
            if (name == 0) {
                func_01F0C090(D_0019D4A0, 0x326);
            }
            if (func_0011A8A0((const char *)name, (const char *)key) == 0) {
                return *list;
            }
        }
        i++;
        list++;
    } while (i < 0x100);
    return 0;
}
