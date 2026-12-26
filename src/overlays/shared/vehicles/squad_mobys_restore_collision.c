/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { u8 pad[0x10]; s32 f10; } Type3;
typedef struct { u8 pad[0x24]; Type3 *f24; } Type2;
typedef struct { u8 pad[0x98]; s32 f98; } Type4;
typedef struct { u8 pad[0x1D0]; void *f1D0[4]; } Type1;

extern void func_005A8620(void);
extern void *func_L00_005F2FB8(void);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern u8 squad_collision_hidden_slots[];
u8 squad_collision_hidden = 0;

// Copies a field from each active slot's object in one table into the matching slot of another.
void squad_mobys_restore_collision(void) {
    s32 i;

    func_005A8620();
    if (multiplayer_match_mode == 0 && coop_campaign_active == 0) {
        for (i = 0; i < 4; i++) {
            if (squad_collision_hidden_slots[i] != 0) {
                Type1 *dst = func_L00_005F2FB8();
                Type1 *src = func_L00_005F2FB8();
                ((Type4 *)dst->f1D0[i])->f98 = ((Type2 *)src->f1D0[i])->f24->f10;
            }
        }
    }
    squad_collision_hidden = 0;
}
