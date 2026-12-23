/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7270 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_00408490(void *, void *, void *);
extern s32 func_00408608(void *);
extern u8 D_003CCED0[];

/* Looks up the entry stored under D_003CCED0 in x (func_00408490), stores it in *obj and returns func_00408608 of it,
 * or the lookup's error. */
s32 func_003FFAC0(void **obj, void *x) {
    s32 err;

    if ((err = func_00408490(x, obj, D_003CCED0)) != 0) {
        return err;
    }
    return func_00408608(*obj);
}
