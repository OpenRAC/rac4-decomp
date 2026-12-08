/* PAL SCES_532.85 near miss.
 * SIZE ours 244 / disc 248. Restores the unsigned slot scan and the name at slot+0x10. The five remaining reference-position differences concern slot reloads, the GP read and loop alignment; all seven target identities are established.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007122B0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_007122B0.c --diff
 */
#include "common.h"

typedef struct Slot {
    s32 id;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s32 fC;
    u8 name[16];
    s32 f20;
    s32 f24;
    s32 f28;
} Slot;

extern Slot D_003B1738[];
extern unsigned char D_L00_003F4210[];
extern char *func_0011A9EC(char *dst, const char *src);

s32 D_L00_00220BC4 = 0;

/* Copy a slot name into the first empty entry, then clear that slot. */
s32 func_L00_007122B0(s32 id)
{
    s32 index;
    s32 found;
    unsigned char *entry; const char *name;
    s32 n;
    Slot *slot;

    index = 0;
    if (id != D_003B1738[0].id) {
        do {
            index++;
            if (index >= 5) {
                break;
            }
        } while (id != D_003B1738[index].id);
    }
    found = -1;
    if (index != 5) {
        found = index;
    }
    if (found != -1) {
        name = (const char *)D_003B1738[found].name; entry = D_L00_003F4210;
        n = 0;
        while (n < 5) {
            if (*entry == '\0') {
                func_0011A9EC((char *)entry, name);
                break;
            }
            entry += 15;
            n++;
        }
        slot = &D_003B1738[found];
        slot->f24 = -1;
        slot->id = -1;
        slot->f4 = 0;
        slot->f8 = 0;
        slot->fC = -1;
        slot->name[0] = 0;
        slot->f20 = 0;
        slot->f28 = D_L00_00220BC4;
    }
    return 0;
}
