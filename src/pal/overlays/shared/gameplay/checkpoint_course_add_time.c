#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct State {
    u8 pad0[0x70];
    f32 difficulty_time_scale[5];
    u16 timer;
} State;

typedef struct Moby {
    u8 pad0[0xAC];
    State *vars;
} Moby;

extern s32 game_difficulty;

/* Adds the given number of seconds, scaled by the difficulty factor, to the course timer (in
   60ths). */
void checkpoint_course_add_time(Moby *moby, s32 seconds)
{
    s32 difficulty = game_difficulty;
    State *pvars = moby->vars;
    s32 frames = seconds * 50.0f;

    frames = frames * pvars->difficulty_time_scale[difficulty];
    pvars->timer += frames;
}