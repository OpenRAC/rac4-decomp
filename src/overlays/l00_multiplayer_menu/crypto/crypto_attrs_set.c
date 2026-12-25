#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E48A8 (src/levels/39_multiplayer_menu/L39_004E48A8.c, GPL-3.0), the same code in both games. */

extern s32 crypto_attrs_insert(s32, s32 *, s32);
/* Packs its arguments into a temporary attribute record and inserts it into attrs with the copy
   bit enabled. */
s32 crypto_attrs_set(s32 attrs, s32 group, s32 id, s32 arg3, s32 arg4, s32 arg5, s32 flags) {
    s32 record[6];
    record[0] = group;
    record[1] = id;
    record[4] = arg5;
    record[3] = arg4;
    record[2] = arg3;
    record[5] = flags & ~8;
    return crypto_attrs_insert(attrs, record, flags & ~8);
}
