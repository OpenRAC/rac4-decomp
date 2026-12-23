#include "common.h"

typedef struct { s32 cap; s32 n; u64 *d; } S;

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
    void *f10;
    void *f14;
    void *f18;
} Type1;

extern s32 func_0040F5D0(S *, S *, S *, S *, s32);
extern s32 func_0040FB98__pal();
extern s32 func_0040FC30();
extern s32 func_00410728__pal();
extern s32 func_00411388();
extern s32 func_00411B20__pal();
extern s32 func_004106A0__pal();

/* Fills a table of seven handlers, using the built-in one for each argument that is null. */
void func_00408E40__pal(Type1 *t, void *a, void *b, void *c, void *d, void *e, void *f, void *g)
{
    if (a != 0) {
        t->f0 = a;
    } else {
        t->f0 = func_0040F5D0;
    }
    if (b != 0) {
        t->f4 = b;
    } else {
        t->f4 = func_0040FB98__pal;
    }
    if (c != 0) {
        t->f8 = c;
    } else {
        t->f8 = func_0040FC30;
    }
    if (d != 0) {
        t->fC = d;
    } else {
        t->fC = func_00410728__pal;
    }
    if (e != 0) {
        t->f10 = e;
    } else {
        t->f10 = func_00411388;
    }
    if (f != 0) {
        t->f14 = f;
    } else {
        t->f14 = func_00411B20__pal;
    }
    if (g != 0) {
        t->f18 = g;
    } else {
        t->f18 = func_004106A0__pal;
    }
}
