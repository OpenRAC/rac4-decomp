#ifndef RAC4_MENU_TOKEN_H
#define RAC4_MENU_TOKEN_H

#include "common.h"

typedef struct {
    s32 flags;
    s32 fields[4];
} MenuToken;

void func_0040A9D0(u32 *index, const MenuToken *tokens);

#endif
