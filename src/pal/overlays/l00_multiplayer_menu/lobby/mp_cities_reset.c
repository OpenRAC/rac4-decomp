#include "common.h"
#include "names/pal/levels.h"

void mp_city_list_recycle_queue(void *object, void *queue);

/* Resets the city list's flags and ids and empties its queue. */
void mp_cities_reset(void *cities) {
    (*(s8 *)((s8 *)(cities) + (0))) = 0;
    (*(s32 *)((s8 *)(cities) + (4))) = -1;
    (*(s32 *)((s8 *)(cities) + (8))) = -1;
    (*(s8 *)((s8 *)(cities) + (0xC))) = 0;
    (*(s8 *)((s8 *)(cities) + (0xD))) = 0;
    mp_city_list_recycle_queue((*(void **)((s8 *)(cities) + (0x20))), (u8 *)cities + 0x14);
}
