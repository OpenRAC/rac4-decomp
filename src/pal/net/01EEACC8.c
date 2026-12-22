/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct { char _p0[0x698]; char f698[0x8004]; s32 f869C; } Obj;
typedef struct { s32 n; void *p; } Scan;
extern void *func_01EEB110(Obj *, void *);
extern s32 func_01EEB1B0(Obj *, void **, s32 *);
extern void func_01F0C090(char *, s32);
extern char D_0019B8F0[];

/* Parses the buffer of the object item by item and returns the count; reports and sets the state on failure. */
s32 func_01EEACC8__pal(Obj *o) {
    Scan s;
    s.n = 0;
    s.p = o->f698;
    s.p = func_01EEB110(o, s.p);
    if (s.p == 0) {
        func_01F0C090(D_0019B8F0, 0x2B3);
        o->f869C = 0x258;
    } else {
        while (func_01EEB1B0(o, &s.p, &s.n) != 0) {
        }
    }
    return s.n;
}
