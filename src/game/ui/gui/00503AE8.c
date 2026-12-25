#include "common.h"

extern s32 func_0015DB80(s32, s32);
extern void *func_005010E0(void);
extern void *func_005011A8(void *, s32);
extern s32 func_00503B88(s32);
extern u8 D_222038[];
/* Allocates a list of 16 events from the manager's second pool and constructs it; returns 0 on
   failure. */
s32 func_00503AE8(void) {
    u8 *object = D_222038;
    u8 *entry;
    u8 *table;
    s32 (*method)(void *, s32);
    s32 value;
    if (*(s32 *)(object + 4) == 0) object = func_005010E0();
    entry = func_005011A8(object, 2);
    table = *(u8 **)entry;
    method = *(s32 (**)(void *, s32))(table + 8);
    value = method(entry, 0xC0);
    if (value != 0) return func_00503B88(func_0015DB80(0xC0, value));
    return 0;
}
