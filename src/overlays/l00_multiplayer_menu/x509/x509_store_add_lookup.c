/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_00505EE8). */
typedef struct Type2 Type2;
typedef struct {
    s32 f0;
    s32 (*init)(Type2 *);
} Type3;
typedef struct Type4 Type4;

typedef struct {
    s32 count;
    void **items;
} Type5;

extern s32 func_L00_005081E0(void *, void *);

/* Returns the store lookup that uses the given method, creating it and adding it to the store if
   needed. Returns null on failure. */
void *X509_STORE_add_lookup(void *store, s32 method) {
    Type5 *list = *(Type5 **)((u8 *)store + 8);
    s32 i;
    void *lookup;

    for (i = 0; i < list->count; i++) {
        lookup = list->items[i];
        if (method == *(s32 *)((u8 *)lookup + 8)) {
            return lookup;
        }
    }
    lookup = func_L00_00541B60((Type3 *)method);
    if (lookup != 0) {
        *(void **)((u8 *)lookup + 0x10) = store;
        if (func_L00_005081E0(*(void **)((u8 *)store + 8), lookup)) {
            return lookup;
        }
        X509_LOOKUP_free((Type4 *)lookup);
    }
    return 0;
}
