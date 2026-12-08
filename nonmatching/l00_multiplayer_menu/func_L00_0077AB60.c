/* NTSC-U: SIZE ours 56 / disc 52.
 * The inverted condition puts the slot path behind the retail branch direction.
 * The two paths still require separate high address loads. The legacy 32-byte
 * extent also cuts the indexed return path.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0077AB60 nonmatching/l00_multiplayer_menu/func_L00_0077AB60.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x500];
    s32 f500[10];
} Type1;

extern u8 D_172160[];
extern u8 D_001E08A3[];
extern Type1 D_1E0D78[];

/* Reads the slot value, using the common override for flagged slots. */
s32 func_L00_0077AB60(s32 slot)
{
    if (D_172160[slot + 0x7F9] == 0) {
        return D_1E0D78[0].f500[slot];
    }
    return D_001E08A3[0];
}
