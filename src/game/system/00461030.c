#include "common.h"
#include "names/resident_data.h"

/* Release the pending state and clear its request flags. */
extern u8 iop_extra_modules_loaded;
extern s32 D_0021DD44;
extern char D_00209148[], D_003D08A8[];
extern void func_00460110(void);
extern void func_00460AA8(void *, s32, void *);
/* When the second module list is loaded, finishes and resets it and clears the loaded flag. */
void func_00461030(void)
{
    if (iop_extra_modules_loaded) {
        func_00460110();
        func_00460AA8(D_00209148, 1, D_003D08A8);
        D_0021DD44 = 0;
        iop_extra_modules_loaded = 0;
    }
}
