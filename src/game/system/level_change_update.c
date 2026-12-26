#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct State {
    u16 a, count;
    u8 pad[0x10];
    s32 last;
} State;
extern State level_change_state;
extern s32 game_state, game_frame_count;
typedef s32 (*Primary)(s32);
typedef void (*Secondary)(s32);
Primary level_change_update_callback = 0;
Secondary D_0022093C = 0;
u32 scene_chunk_flags = 0;
extern void particle_update_all(void);
/* Runs one frame of the level change: calls the installed update routine, updates particles when
   the scene has them, calls the second routine and returns the first one's result. */
s32 level_change_update(s32 arg)
{
    s32 result;
    game_state = 6;
    level_change_state.count++;
    result = level_change_update_callback(arg);
    if (scene_chunk_flags & 16)
        particle_update_all();
    if (D_0022093C)
        D_0022093C(arg);
    game_frame_count = (s32)((u32)game_frame_count + 1);
    return result;
}
