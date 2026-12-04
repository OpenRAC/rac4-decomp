#ifndef RAC4_MENU_LOOKUP_H
#define RAC4_MENU_LOOKUP_H

#include "common.h"

typedef struct MenuLookupSpec MenuLookupSpec;

MenuLookupSpec *func_L00_005419C8(void);
MenuLookupSpec *func_L00_005487A8(void);
s32 func_L00_00548148(void *context, MenuLookupSpec *spec, s32 a, s32 b, s32 c, s32 d);

static inline s32 run_menu_lookup(MenuLookupSpec *(*get_spec)(void), s32 a, s32 b, s32 c, s32 d)
{
    return func_L00_00548148(NULL, get_spec(), a, b, c, d);
}

#endif
