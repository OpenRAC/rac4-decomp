/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004DEE70 (src/levels/39_multiplayer_menu/L39_004DEB90.c, GPL-3.0), the same code in both games. */

typedef struct { int n; int *items; } PtrStack;
typedef struct {
    long f0;
    s32 f8;
    s32 pad;
    void (*f10)(s32, s32, PtrStack **, s32, long, s32);
} ExDataFuncs;
typedef struct { s32 n; ExDataFuncs **items; } ExDataFuncList;
extern void sk_free(PtrStack *);
/* Calls each registered free callback for the object's extra data, then frees the list. */
void crypto_free_ex_data(ExDataFuncList *funcs, s32 object, PtrStack **data_ptr) {
    s32 i;
    s32 n;
    ExDataFuncs *entry;
    if (funcs != 0) {
        n = funcs->n;
        for (i = 0; i < n; i++) {
            entry = funcs->items[i];
            if (entry != 0 && entry->f10 != 0) {
                entry->f10(object, crypto_get_ex_data(data_ptr, i), data_ptr, i, entry->f0, entry->f8);
            }
        }
    }
    if (*data_ptr != 0) {
        sk_free(*data_ptr);
        *data_ptr = 0;
    }
}
