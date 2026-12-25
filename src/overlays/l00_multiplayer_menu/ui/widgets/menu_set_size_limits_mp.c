#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 f00[0x8C];
    s32 f8C;
    s32 f90;
} Type1;

extern Type1 D_0023EA60;

/* Stores two size limits in D_0023EA60, using 0x40 and 0x10 for arguments that are 0. */
void menu_set_size_limits_mp(s32 first_limit, s32 second_limit) {
    s32 v = first_limit ?: 0x40;
    s32 w = second_limit ?: 0x10;
    D_0023EA60.f8C = v;
    D_0023EA60.f90 = w;
}
