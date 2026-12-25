/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct ExDataFuncs ExDataFuncs;
struct ExDataFuncs {
    u64 f0;
    s32 f8;
    void (*new_func)(s32, s32, s32 *, s32, u64, s32);
};

typedef struct ExDataFuncList {
    s32 count;
    ExDataFuncs **items;
} ExDataFuncList;

s32 crypto_get_ex_data(s32 *, s32);

/* Clears the object's extra data list and calls each registered new callback. */
void crypto_new_ex_data(ExDataFuncList *funcs, s32 object, s32 *data_ptr) {
    s32 count;
    s32 i;
    ExDataFuncs *entry;

    *data_ptr = 0;
    if (funcs == 0) return;
    count = funcs->count;
    for (i = 0; i < count; i++) {
        entry = funcs->items[i];
        if (entry != 0 && entry->new_func != 0) {
            entry->new_func(object, crypto_get_ex_data(data_ptr, i), data_ptr, i, entry->f0, entry->f8);
        }
    }
}
