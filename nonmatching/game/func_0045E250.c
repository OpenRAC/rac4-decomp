/* Not matching yet: SIZE ours 276 / disc 268. Array scan setup, pointer scheduling and key register differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_0045E250 nonmatching/game/func_0045E250.c --diff
 */
#include "common.h"

extern s32 func_0045DF28(void);
extern s32 func_0045DF58(s32);
extern s32 D_0021DE74;
extern u16 D_001F7788[];

/* Move a permitted ID to the end of the list, adding it if absent. */
s32 func_0045E250(s32 id)
{
    s32 i;
    if (func_0045DF28() || func_0045DF58(id)) {
        return 0;
    }

    for (i = 0; D_001F7788[i] != (u16)id && i < D_0021DE74; ++i) {
    }
    if (i < D_0021DE74) {
        s32 end = D_0021DE74 - 1;
        for (; i < end; ++i) {
            D_001F7788[i] = D_001F7788[i + 1];
        }
        D_001F7788[i] = 0;
        --D_0021DE74;
    }
    D_001F7788[D_0021DE74++] = (u16)id;
    return 1;
}
