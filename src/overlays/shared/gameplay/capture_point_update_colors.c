/* cflags:  */
#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    s32 a;
    s32 b;
} ColorPair;

typedef struct {
    f32 progress;
    s32 from_team;
    s32 to_team;
    u8 padC[0x34 - 0xC];
    u8 target[1];
} CaptureBlend;

typedef struct {
    u8 pad0[0xAC];
    CaptureBlend *blend;
} Owner;

extern ColorPair team_colors[];
extern s32 color_mix(s32, s32, f32);
extern void pad_store_pulse_color(Owner *, void *, s32, s32, f32);

/* Blends the two team colors of a capture point by its progress value and applies them to the
   moby's parts (team 10 is neutral). */
void capture_point_update_colors(Owner *moby)
{
    CaptureBlend *blend = moby->blend;
    f32 progress = blend->progress;
    s32 color_a;
    s32 color_b;

    if (blend->from_team != 10) {
        progress = (progress + 1.0f) * 0.5f;
        if (blend->to_team < blend->from_team) {
            progress = 1.0f - progress;
        }
    } else if (progress < 0.0f) {
        progress = -progress;
    }
    color_a = color_mix(team_colors[blend->from_team].a, team_colors[blend->to_team].a, progress);
    color_b = color_mix(team_colors[blend->from_team].b, team_colors[blend->to_team].b, progress);
    pad_store_pulse_color(moby, blend->target, color_a, color_b, 0.23561946f);
}
