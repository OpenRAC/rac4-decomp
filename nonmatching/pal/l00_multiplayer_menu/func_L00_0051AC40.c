/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing -fno-thread-jumps */
/* PAL SCES_532.85 near miss. BYTES 1/116 (1 word differs).
 * The allocation failure branch at +0x18 goes through the redundant null guard instead of
 * directly to error reporting. All four call relocations agree. The catalogue ends in one word of fill.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0051AC40
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0051AC40.c --diff.
 */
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
