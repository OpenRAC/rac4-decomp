/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004DEA68). */
extern void *func_L00_00540E48(void *);
extern void *func_L00_00540E50(void *);
extern void *func_L00_0051C910(void *);
extern void *func_L00_0051C9C8(void *);
extern s32 func_L00_0051C290(void *, s32, void *);

s32 func_L00_0051A868(void *arg0) {
    void *a;
    void *b;
    void *c;
    s32 ret;

    a = func_L00_00540E48(arg0);
    b = func_L00_0051C910(a);
    if (func_L00_0051C290(b, 1, arg0) == 0) {
        return 0;
    }
    ret = func_L00_0051C290(func_L00_0051C9C8(a), 1, arg0);
    if (ret == 0) {
        return 0;
    }
    c = func_L00_00540E50(arg0);
    if (a != c && c != 0) {
        if (func_L00_0051C290(func_L00_0051C910(c), 0x8001, b) == 0) {
            return 0;
        }
        ret = func_L00_0051C290(func_L00_0051C9C8(c), 0x8001, b);
    }
    return ret;
}
