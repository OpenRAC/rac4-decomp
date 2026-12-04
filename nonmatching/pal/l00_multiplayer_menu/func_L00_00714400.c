/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 44/196 (17 words differ). Reads up to five IDs from the reply. Prologue scheduling and the count and slot registers differ.
 * The five PAL relocations match. The __pal suffix selects the correct catalogue placement.
 * Run python3 tools/check_func.py --version pal func_L00_00714400__pal nonmatching/pal/l00_multiplayer_menu/func_L00_00714400.c --diff.
 */
#include "pal/request_761c88.h"

typedef struct Slot {
    s32 id;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    u32 fC;
    u8 name[16];
    s32 f20;
    s32 f24;
    s32 f28;
} Slot;

extern Slot D_003B1738[];
extern u32 D_L00_003F41B8[];
extern char D_L00_00220C20[];
extern s32 func_0011D9A8(void *dst, const char *format, ...);
extern void func_L00_007106C0(void);

/* Read up to five %08X: values from the reply into the slot fields. */
s32 func_L00_00714400__pal(s32 status, PalRequest761C88 *request)
{
    char *text;
    s32 i;
    s32 ok;
    u32 tmp;
    u32 *saved;
    u8 *slot;

    i = 0;
    ok = 1;
    func_L00_007106C0();
    text = request->text_1b;
    slot = (u8 *)D_003B1738;
    slot += 0xC;
    saved = D_L00_003F41B8;
    do {
        switch (func_0011D9A8(text, D_L00_00220C20, &tmp)) {
        case 1:
            *(u32 *)slot = tmp;
            *saved = tmp;
            text += 9;
            break;
        default:
            ok = 0;
            break;
        }
        saved++;
        slot += sizeof(Slot);
        i++;
    } while (ok != 0 && i < 5);
    return 2;
}
