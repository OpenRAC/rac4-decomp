#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
typedef struct Cache {
    u8 entries[0x20];
    s32 initialized;
} Cache;
extern Cache hud_moby_state;
extern s32 D_001170D0[];
extern void vif0_send_chain_once(const void *packet);
extern char *moby_spawn_pal(s32 classId, s32 privateBytes);
extern void moby_pack_render_fields_pal(void *object, u32 color, u64 first, u64 second, u64 third);
extern void moby_update_bounds(void *object);

/* Returns the moby in HUD slot index, spawning one of the given class at the position when the
   slot is empty; may return 0. */
char *hud_moby_create(s32 index, s32 class_id, const Quadword *position)
{
    char **slot;
    char *object;
    vif0_send_chain_once(D_001170D0);
    hud_moby_state.initialized = 1;
    slot = (char **)((u32)&hud_moby_state + (u32)index * 4U);
    if (*slot != 0)
        return *slot;
    {
        object = moby_spawn_pal(class_id, 0);
        if (object != 0) {
            *slot = object;
            moby_pack_render_fields_pal(object, 0x202020, 14, 14, 0);
            *(s16 *)(object + 0x32) = 0x40;
            *(s16 *)(object + 0x34) = 0x10;
            {
                Quadword newPosition = *position;
                *(u32 *)(object + 0x98) = 0;
                *(Quadword *)(object + 0x10) = newPosition;
            }
            moby_update_bounds(object);
        }
    }
    return object;
}
