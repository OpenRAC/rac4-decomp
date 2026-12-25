/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004DEC08). */
typedef struct { int count; int *items; } PtrStack;

typedef struct ExDataFuncs {
    long argl;
    void *argp;
    void *new_func;
    void *free_func;
    void *dup_func;
} ExDataFuncs;

extern PtrStack *sk_new(int);
extern void ERR_put_error(int, int, int, int, int);
extern int func_L00_005081E0(PtrStack *, int);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);

/* Registers extra data callbacks at slot idx of a list, growing the list as needed. Returns idx,
   or -1 on allocation failure. */
int crypto_set_ex_index(int idx, PtrStack **list_ptr, long argl, void *argp, void *new_func, void *dup_func, void *free_func) {
    int ret = -1;
    ExDataFuncs *funcs;

    if (*list_ptr == 0) {
        *list_ptr = sk_new(0);
    }
    if (*list_ptr == 0) {
        ERR_put_error(0x26, 0x64, 0x21, 0, 0);
        goto err;
    }
    funcs = crypto_malloc(sizeof(ExDataFuncs));
    if (funcs == 0) {
        ERR_put_error(0x26, 0x64, 0x21, 0, 0);
        goto err;
    }
    funcs->argl = argl;
    funcs->argp = argp;
    funcs->new_func = new_func;
    funcs->dup_func = dup_func;
    funcs->free_func = free_func;
    while ((*list_ptr)->count <= idx) {
        if (!func_L00_005081E0(*list_ptr, 0)) {
            ERR_put_error(0x26, 0x64, 0x21, 0, 0);
            crypto_free(funcs);
            goto err;
        }
    }
    (*list_ptr)->items[idx] = (int)funcs;
    ret = idx;
err:
    return ret;
}
