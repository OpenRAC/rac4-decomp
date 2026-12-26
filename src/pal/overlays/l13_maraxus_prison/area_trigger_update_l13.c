/* cflags: -G0 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_13.h"
#include "names/pal/levels.h"
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32; typedef s64 M2C_UNK64;
typedef int solver_s128 __attribute__((mode(TI)));
typedef unsigned int solver_u128 __attribute__((mode(TI)));
typedef solver_s128 s128; typedef solver_u128 u128;
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))
#define M2C_R5900_PAND(a,b) __builtin_pand((u128)(a),(u128)(b))
#define M2C_R5900_POR(a,b) __builtin_por((u128)(a),(u128)(b))
#define M2C_R5900_PCPYLD(a,b) __builtin_pcpyld((u128)(a),(u128)(b))
#define M2C_R5900_PEXTLW(a,b) __builtin_pextlw((u128)(a),(u128)(b))
#define M2C_R5900_PEXTUW(a,b) __builtin_pextuw((u128)(a),(u128)(b))
#define M2C_R5900_PROT3W(a) __builtin_prot3w((u128)(a))

s32 area_contains_point(s128, s32);                       /* extern */
s32 moby_group_count(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK inactive_controller_start(void *);                  /* extern */
M2C_UNK area_trigger_enter_l13(void *);                  /* extern */
M2C_UNK area_trigger_leave_l13(void *);                  /* extern */
extern void *hero_list[];

/* Updates a trigger moby: in state 1 it reacts to each of ten players inside the area named in
   its pvars, and in state 2 it waits for the check on the id at pvars +0x1C to return 0. */
void area_trigger_update_l13(void *moby) {
    s32 wait_id;
    s32 area;
    s32 players_left;
    u8 state;
    void **player_slot;
    void *vars;
    void *player;

    state = M2C_FIELD(moby, u8 *, 0x20);
    vars = M2C_FIELD(moby, void **, 0xAC);
    switch (state) {                               /* irregular */
    case 0:
        inactive_controller_start(moby);
        return;
    case 1:
        players_left = 9;
        player = hero_list[0];
        player_slot = hero_list;
        do {
            if (player != NULL) {
                area = M2C_FIELD(vars, s32 *, 0x18);
                if ((area >= 0) && (area_contains_point(M2C_FIELD(player, s128 *, 0xA0), area) != 0)) {
                    area_trigger_enter_l13(moby);
                }
            }
            player_slot = (void **)((unsigned char *)(player_slot) + (4));
            players_left = players_left - 1;
            player = *player_slot;
        } while (players_left >= 0);
        break;
    case 2:
        wait_id = M2C_FIELD(vars, s32 *, 0x1C);
        if (wait_id >= 0) {
            if (moby_group_count(wait_id, -1, 0) == 0) {
                area_trigger_leave_l13(moby);
            }
        }
        break;
    }
}
