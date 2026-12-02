/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. SIZE 108/116. The compiler omits the second null check before freeing the handle. The catalogue includes a further four bytes of alignment fill.
 * Compare with: python tools/check_func.py --version pal func_L00_0051AC40 nonmatching/pal/l00_multiplayer_menu/func_L00_0051AC40.c --diff
 */
/* The current stock PAL catalogue comparison reports SIZE ours 108 / disc 120. */
#include "pal/l00_hash_table.h"

typedef struct {
    void *f0;
    s32 f4;
    s32 f8;
    s32 fC;
} MenuHandle;

extern s32 func_L00_00541378(MenuHandle *handle);
extern void func_L00_004F89C8(s32 group, s32 code, s32 reason, const char *message, s32 arg);

MenuHandle *func_L00_0051AC40(void)
{
    MenuHandle *handle = func_L00_004FB1D8(sizeof(*handle));

    if (handle != NULL) {
        handle->f0 = NULL;
        handle->fC = 0;
        handle->f8 = 0;
        if (func_L00_00541378(handle) != 0) {
            return handle;
        }
    }
    if (handle != NULL) {
        func_L00_004FB228(handle);
    }
    func_L00_004F89C8(6, 0x75, 0x21, NULL, 0);
    return NULL;
}
