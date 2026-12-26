#include "common.h"
#include "names/game.h"

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define H(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define SH(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define P(p, o) (*(void **)((u8 *)(p) + (o)))

/* Shows the hero's held objects by clearing flag bit 0, then hides the first weapon slot's pair
   again while the flags at 0x2668 or 0x2663 call for it. */
void hero_show_weapons(void *hero) {
    s32 state;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_v0;
    void *main_object;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    u8 *slot;

    main_object = P(hero, 0x634);
    H(main_object, 0x34) = (u16)(H(main_object, 0x34) & 0xFFFE);
    state = W(hero, 0x25CC);
    if ((state == 0x99) || (state == 0x31)) {
        W(P(hero, 0x634), 0x98) = 0;
    } else {
        temp_v0 = P(hero, 0x634);
        W(temp_v0, 0x98) = W(P(temp_v0, 0x24), 0x10);
    }
    slot = hero;
    do {
        temp_v1_3 = P(slot, 0x22F0);
        if (temp_v1_3 != 0) H(temp_v1_3, 0x34) = (u16)(H(temp_v1_3, 0x34) & 0xFFFE);
        temp_v1_4 = P(slot, 0x22F4);
        slot += 0x50;
        if (temp_v1_4 != 0) H(temp_v1_4, 0x34) = (u16)(H(temp_v1_4, 0x34) & 0xFFFE);
    } while ((s32)slot < (s32)((u8 *)hero + 0x1E0));
    if ((W(hero, 0x2EE8) != 0) && (W(hero, 0x2318) == 1)) {
        temp_v1_5 = P(hero, 0x22F0);
        if (temp_v1_5 != 0) H(temp_v1_5, 0x34) = (u16)(H(temp_v1_5, 0x34) | 1);
        temp_v1_6 = P(hero, 0x22F4);
        if (temp_v1_6 != 0) H(temp_v1_6, 0x34) = (u16)(H(temp_v1_6, 0x34) | 1);
    }
    if (((B(hero, 0x2668) != 0) && (W(hero, 0x2318) == 1)) || (B(hero, 0x2663) != 0)) {
        temp_a0 = P(hero, 0x22F0);
        if (temp_a0 != 0) {
            H(temp_a0, 0x34) = (u16)(H(temp_a0, 0x34) | 0x41);
            temp_a0_2 = P(hero, 0x22F0);
            if (SH(temp_a0_2, 0xBC) == 0x1094) {
                temp_a0_3 = P(P(temp_a0_2, 0xAC), 0x64);
                H(temp_a0_3, 0x34) = (u16)(H(temp_a0_3, 0x34) | 0x41);
            }
        }
    }
}
