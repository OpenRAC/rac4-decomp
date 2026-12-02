/* cflags: -O2 -G8 */
/* PAL SCES_532.85 near miss.
 * BYTES 44/128 (19 words differ). Stores the record defaults in a different order. The second shared-byte
 * load is scheduled later.
 * The fill call and first global load pass the position-based audit. For the second load, the same check
 * reads a retail store because of the one-word shift. The retail load at 00756950 independently resolves to
 * D_L00_00221490 at 00221490. Callers pass a 0x1E0-byte member of D_003DB030. Reconcile this layout
 * projection with PalMenuHandoffRecord before integration.
 * Run python3 tools/check_func.py --version pal func_L00_00756918
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00756918.c --diff.
 */
#include "common.h"
typedef struct Rec {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 pad06[2];
    s32 f08;
    u8 f0C;
    u8 f0D;
    u8 pad0E[2];
    s32 f10;
    u8 f14;
    u8 f15;
    u8 pad16[2];
    s32 f18;
    u8 f1C;
    u8 f1D;
    u8 pad1E[0x2D - 0x1E];
    u8 f2D;
    u8 pad2E[0x40 - 0x2E];
    u8 f40;
    u8 pad41[0x161 - 0x41];
    u8 f161;
    s16 f162;
    u8 pad164[0x1E0 - 0x164];
} Rec;

extern u8 D_L00_00221490[];
extern void *func_0011A518(void *, s32, u32);

/* Clear a 0x1E0 menu record and plant the default flags, counts and the shared byte. */
void func_L00_00756918(Rec *obj) {
    func_0011A518(obj, 0, 0x1E0);
    obj->f1D = D_L00_00221490[0];
    obj->f1C = 1;
    obj->f2D = D_L00_00221490[0];
    obj->f18 = 0x32;
    obj->f162 = 0x300;
    obj->f40 = 1;
    obj->f04 = 1;
    obj->f05 = 1;
    obj->f08 = 0x32;
    obj->f0C = 1;
    obj->f0D = 1;
    obj->f10 = 0x32;
    obj->f14 = 1;
    obj->f15 = 1;
    obj->f161 = 1;
}
