/* Not matching yet: BYTES 38/360 (14 words differ). Updated PAL state and flags. Setup of the list scan differs. */
/* Reproduce with python tools/check_func.py --version pal func_004C0318 nonmatching/pal/game/func_004C0318.c --diff */
#include "common.h"

extern s32 func_004BFA60(u32 kind);
extern s32 func_004C0CD0(s32 arg0);
extern s32 func_004C0DD0(s32 arg0);
extern s32 func_004C0E80(u32 arg0);
extern s32 func_004C0F78(u32 value);
extern s32 func_00505B20(void);
extern s32 D_0021DE98;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_0021F218;
extern u8 D_0030B358[];

static inline s32 func_004C0318_entry(s32 aux, s32 index)
{
    if (index < 0) {
        index = *(s32 *)(aux + 0x54);
        if (index < 0) {
            return 0;
        }
    }
    return *(s32 *)(aux + 0x34) + index * 0x18;
}

/* Finds the entry index in the current slot's list matching the active kind. */
s32 func_004C0318(void)
{
    s32 result;
    s32 first;
    s32 object;
    s32 kind;
    s32 have;
    s32 need;
    s32 aux;
    s32 i;
    s32 p;
    s32 v;

    result = -1;
    first = 1;
    object = (s32)(D_0030B358 + func_00505B20() * 0x258);
    kind = func_004BFA60(D_0021F218);
    if (kind == -1) {
        need = func_004C0DD0(D_0021DE98);
        have = func_004C0CD0(D_0021DE98);
    } else {
        need = func_004C0F78(kind);
        have = func_004C0E80(kind);
    }
    aux = object + 0x1EC;
    if (have < need) {
        for (i = 0; i < *(s32 *)(aux + 0x50); i++) {
            p = *(s32 *)(func_004C0318_entry(aux, i) + 8);
            if (*(s32 *)(p + 8) == 0) {
                v = *(s32 *)(p + 4);
                if (D_0021EE54 == 0 && D_0021EE58 == 1) {
                    v += 0x14;
                }
                if (v == D_0021DE98) {
                    result = i;
                }
            } else if (*(s32 *)(p + 4) == kind && first) {
                result = i;
                first = 0;
            }
        }
    }
    return result;
}
