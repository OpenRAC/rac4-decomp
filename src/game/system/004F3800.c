#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct State {
    u16 a, count;
    u8 pad[0x10];
    s32 last;
} State;
extern State D_001DFC40;
extern s32 game_state, game_frame_count;
typedef s32 (*Primary)(s32);
typedef void (*Secondary)(s32);
Primary D_00220938 = 0;
Secondary D_0022093C = 0;
u32 scene_chunk_flags = 0;
extern void func_00490BC8(void);
/* Runs one frame of the level change: calls the installed update routine, updates particles when
   the scene has them, calls the second routine and returns the first one's result. */
s32 func_004F3800(s32 arg)
{
    s32 result;
    game_state = 6;
    D_001DFC40.count++;
    result = D_00220938(arg);
    if (scene_chunk_flags & 16)
        func_00490BC8();
    if (D_0022093C)
        D_0022093C(arg);
    game_frame_count = (s32)((u32)game_frame_count + 1);
    return result;
}
