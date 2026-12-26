#include "common.h"
#include "names/pal/levels.h"

u8 *dark_cathedral_boss_get_spawn_record(void *object)
{
    u8 *state = *(u8 **)((u8 *)object + 0xAC);

    return state + 0x458;
}
