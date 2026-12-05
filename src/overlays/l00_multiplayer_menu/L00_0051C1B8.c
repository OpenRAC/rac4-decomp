/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004E03B8). */
/* OpenSSL OBJ_NAME_get */
typedef struct {
    s32 type;
    s32 alias;
    const char *name;
    const char *data;
} Type2;
extern void *D_004A03AC __attribute__((section(".data")));
extern s32 func_L00_0051C080(void);
extern Type2 *func_L00_004F8BE0(void *, Type2 *);

const char *func_L00_0051C1B8(const char *name, s32 type) {
    Type2 on, *ret;
    s32 num = 0;
    s32 alias;

    if (name == 0) {
        return 0;
    }
    if (D_004A03AC == 0 && !func_L00_0051C080()) {
        return 0;
    }
    alias = type & 0x8000;
    type &= ~0x8000;
    on.name = name;
    on.type = type;
    for (;;) {
        ret = func_L00_004F8BE0(D_004A03AC, &on);
        if (ret == 0) {
            return 0;
        }
        if (ret->alias && !alias) {
            if (++num > 10) {
                return 0;
            }
            on.name = ret->data;
        } else {
            return ret->data;
        }
    }
}
