#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0[10][16];
    u8 fA0[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[10];
    u8 f10E[10];
} Type1;

extern Type1 *match_setup;
extern u8 D_001723B0[];
extern u8 *mp_session;
extern void func_L00_0075C0B0(u8 *obj, s32 a1, s32 a2);
extern s32 mp_lobby_slot_is_local(s32 arg0, s32 arg1, s32 *arg2);
extern void func_L00_007700A8(u8 *, s32, u8 *, s32, s32, s32, u8 *);

/* Clears the ready state of a local player's lobby slot: the host writes it directly and
   publishes the slot, a guest sends request 1 or 2 depending on the local player index. */
void func_L00_0075C8F8(u8 *page, s32 slot) {
    s32 local_index;
    u8 *x;

    if (mp_lobby_slot_is_local((s32)page, slot, &local_index) != 0) {
        if (D_001723B0[0] != 0) {
            x = *(u8 **)(mp_session + 0x48);
            match_setup->f10E[slot] = 0;
            func_L00_007700A8(x, slot, match_setup->f0[slot], match_setup->fF0[slot], match_setup->fFA[slot],
                              match_setup->f10E[slot], match_setup->fA0[slot]);
        } else if (local_index == 0) {
            func_L00_0075C0B0(page, 1, slot);
        } else {
            func_L00_0075C0B0(page, 2, slot);
        }
    }
}
