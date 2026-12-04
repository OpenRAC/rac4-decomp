/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85. SIZE 176/184. The lookup returns two record words and a pointer to the remaining words. The entry branch, count reload and register allocation differ.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00533C78 nonmatching/pal/l00_multiplayer_menu/func_L00_00533C78.c --diff
 * On Windows, set EE296_WSL_DISTRO to the installed distro and pass LC_ALL=C through WSLENV.
 */
#include "common.h"

typedef struct {
    u32 key;
    s32 offset;
} TransformIndex;

typedef struct {
    s32 count;
    TransformIndex index[0];
} TransformTable;

extern TransformTable D_L00_00545868;

void func_L00_00533C78(u32 key, u32 *baseOffset, s32 *limit, const u32 **entries) {
    if (key == 0) {
        *baseOffset = 0;
        *limit = 0;
        *entries = 0;
        return;
    }
    {
        TransformTable *table = &D_L00_00545868;
        s32 offset = -1;
        s32 i;

        for (i = 0; i < table->count; i++) {
            if ((table->index[i].key >> 1) == key) {
                offset = table->index[i].offset;
                break;
            }
        }
        if (offset >= 0) {
            u8 *end = (u8 *)table;
            const u32 *entry;
            end += table->count * sizeof(TransformIndex) + sizeof(s32);
            entry = (const u32 *)(end + offset);
            *baseOffset = entry[0];
            *limit = entry[1];
            *entries = entry + 2;
            return;
        }
    }
    *baseOffset = 0;
    *limit = 0;
    *entries = 0;
}
