#include "common.h"

extern s32 D_00169BBC_[];
extern s32 D_00169C88_[];
extern s32 D_00169C94_[];
#define D_00169BBC (D_00169BBC_[0])
#define D_00169C88 (D_00169C88_[0])
#define D_00169C94 (D_00169C94_[0])

/* Stores a callback and its argument and sets the state word to 3. Returns 0. */
s32 func_01ED4760(s32 callback, s32 user_data) {
    D_00169C94 = callback;
    D_00169C88 = user_data;
    D_00169BBC = 3;
    return 0;
}
