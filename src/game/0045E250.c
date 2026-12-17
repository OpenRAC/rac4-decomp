/* cflags: */
/* C from the PAL source src/pal/game/0045EA68.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern u16 D_001F7788[];
extern s32 D_0021DE74;
extern s32 func_0045DF28(s32);
extern s32 func_0045DF58(s32);

// MRU list
s32 func_0045E250(s32 id) {
    s32 i;
    u16 key;

    if (func_0045DF28(id) != 0) {
        return 0;
    }
    if (func_0045DF58(id) != 0) {
        return 0;
    }
    key = id;
    for (i = 0; D_001F7788[i] != key && i < D_0021DE74; i++) {
    }
    if (i < D_0021DE74) {
        for (; i < D_0021DE74 - 1; i++) {
            D_001F7788[i] = D_001F7788[i + 1];
        }
        D_001F7788[i] = 0;
        D_0021DE74--;
    }
    D_001F7788[D_0021DE74++] = key;
    return 1;
}
