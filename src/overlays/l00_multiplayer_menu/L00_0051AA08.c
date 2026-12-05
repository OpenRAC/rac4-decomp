/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004DEC08). */
typedef struct { int n; int *items; } L;

typedef struct Type2 {
    long argl;
    void *argp;
    void *new_func;
    void *free_func;
    void *dup_func;
} Type2;

extern L *func_L00_00508028(int);
extern void func_L00_004F84C8(int, int, int, int, int);
extern int func_L00_005081E0(L *, int);
extern void *func_L00_004FACD8(s32);
extern void func_L00_004FAD28(void *);

int func_L00_0051AA08(int idx, L **skp, long argl, void *argp, void *new_func, void *dup_func, void *free_func) {
    int ret = -1;
    Type2 *a;

    if (*skp == 0) {
        *skp = func_L00_00508028(0);
    }
    if (*skp == 0) {
        func_L00_004F84C8(0x26, 0x64, 0x21, 0, 0);
        goto err;
    }
    a = func_L00_004FACD8(sizeof(Type2));
    if (a == 0) {
        func_L00_004F84C8(0x26, 0x64, 0x21, 0, 0);
        goto err;
    }
    a->argl = argl;
    a->argp = argp;
    a->new_func = new_func;
    a->dup_func = dup_func;
    a->free_func = free_func;
    while ((*skp)->n <= idx) {
        if (!func_L00_005081E0(*skp, 0)) {
            func_L00_004F84C8(0x26, 0x64, 0x21, 0, 0);
            func_L00_004FAD28(a);
            goto err;
        }
    }
    (*skp)->items[idx] = (int)a;
    ret = idx;
err:
    return ret;
}
