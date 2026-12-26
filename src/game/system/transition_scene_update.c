/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad0[0x24];
    MobyClass *moby_class;
    u8 pad28[0x69 - 0x28];
    s8 alpha;
    u8 pad6A[0x70 - 0x6A];
    f32 scale;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 elapsed_frames;
    u8 pad78[0x80 - 0x78];
    s16 frame_count;
    u8 pad82[0x1F0 - 0x82];
    Moby *mobys;
} LevelLoadState;

typedef struct {
    u8 pad0[0x50];
    u8 advance_done;
    u8 is_ending;
} MessageScreen;

extern u32 moby_array;
extern u32 moby_list_start;
extern LevelLoadState level_load_state;
extern MessageScreen message_screen;

extern void moby_recenter_bounds(u32 arg);
extern s32 transition_scene_advance(void);

/* Updates the transition scene for a frame and returns 1 when it may end. Near the end of a
   final scene it shrinks and fades out the first object. */
s32 transition_scene_update(s32 allow_end)
{
    u32 moby_address;
    s32 done;
    f32 fraction;
    Moby *moby;

    moby_address = moby_array;
    done = 0;
    while (moby_address < moby_list_start) {
        moby_recenter_bounds(moby_address);
        moby_address += 0x100;
    }
    message_screen.advance_done = transition_scene_advance();
    if (message_screen.advance_done != 0 && allow_end != 0) {
        done = message_screen.is_ending != 0;
    }
    if (message_screen.is_ending != 0 && level_load_state.frame_count - 0x50 < level_load_state.elapsed_frames) {
        fraction = (f32)(level_load_state.frame_count - level_load_state.elapsed_frames - 4) * 0.013157895f;
        fraction = fraction < 0.0f ? 0.0f : fraction;
        moby = level_load_state.mobys;
        moby->scale = moby->moby_class->scale * fraction;
        moby->alpha = -0x80 - (s32)(fraction * 128.0f);
    }
    return done;
}
