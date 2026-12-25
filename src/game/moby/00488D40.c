#include "common.h"
#include "names/game_data.h"
extern int D_003F0E80[];
extern unsigned char D_003D8C70[];
extern unsigned char D_003F0E8C[];
extern unsigned char moby_class_slot[];
extern short extra_class_ids[];
extern unsigned char D_00243380[];
extern unsigned char D_00246150[];
/* Select a record from the active table. */
unsigned char *func_00488D40(int index) {
    int slot;
    if (D_003F0E80[0] == -1) return D_003D8C70;
    slot = moby_class_slot[index];
    if (slot == 255) return D_003F0E8C;
    if (extra_class_ids[slot] != index) return D_003F0E8C + D_00246150[slot] * 32;
    return D_003F0E8C + D_00243380[slot] * 32;
}
