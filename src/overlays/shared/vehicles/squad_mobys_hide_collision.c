/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { s8 pad[0x1D0]; s32 members[4]; } Squad;
extern void func_005A8628(void);
extern void func_L00_005BCAE0(void *, s32, s32);
extern Squad *func_L00_005F2FB8(void);
extern s32 multiplayer_match_mode_view[];
#define D_0021E824 (D_0021E824_[0])
extern s32 coop_campaign_active_view[];
#define D_0021E828 (D_0021E828_[0])
extern u8 squad_collision_hidden_slots[4];
u8 squad_collision_hidden = 0;

// Collect per-slot pending flags into `squad_collision_hidden_slots` and set `squad_collision_hidden`.
void squad_mobys_hide_collision(void) {
    s32 i;
    s32 p;
    u32 f;

    func_005A8628();
    if (multiplayer_match_mode == 0 && coop_campaign_active == 0) {
        func_L00_005BCAE0(squad_collision_hidden_slots, 0, 4);
        i = 0;
        f = (u32)squad_collision_hidden_slots;
        do {
            p = func_L00_005F2FB8()->members[i];
            if (p != 0 && *(s32 *)(p + 0x98) != 0) {
                *(u8 *)(i + f) = 1;
                *(s32 *)(p + 0x98) = 0;
            }
            i++;
        } while (i < 4);
    }
    squad_collision_hidden = 1;
}
