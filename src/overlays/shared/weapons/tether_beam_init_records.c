#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct PalDrawParameters PalDrawParameters;

typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[3];
    u32 f0C;
    u8 pad10[0x30];
} BeamDrawRecord;

typedef struct {
    u8 pad00[0x34];
    const PalDrawParameters *f34[4];
    u8 pad44[0x1C];
    BeamDrawRecord spark_records[4][2];
} TetherBeamVars;

typedef struct {
    u8 pad00[0xAC];
    TetherBeamVars *pvars;
} Moby;

extern void effect_pieces_randomize_motion(s32, s32 *, s32, s32, s32);
extern s32 draw_camera;
extern PalDrawParameters tether_beam_odd_record_preset;
extern PalDrawParameters tether_beam_even_record_preset;

u32 tether_beam_spark_colors[2] = { 0x80805040, 0x40007EFF };
u32 D_002215F8[2] = { 0x40803020, 0x20000080 };

/* Initialize a pair of render records and apply their per-record settings. */
static inline void init_draw_pair(BeamDrawRecord *records, const u32 *first, const u32 *second,
                                 const PalDrawParameters *parameters)
{
    s32 i;

    effect_pieces_randomize_motion((s32)&draw_camera, (s32 *)records, 2, (s32)parameters, 1);
    for (i = 0; i < 2; i++) {
        records[i].f08 = 0;
        records[i].f0C = 0;
        records[i].f00 = first[i];
        records[i].f04 = second[i];
    }
}

/* Sets up the four record pairs of the moby's data, alternating between two presets. */
void tether_beam_init_records(Moby *moby)
{
    TetherBeamVars *vars = moby->pvars;
    s32 i;

    for (i = 0; i < 4; i++) {
        vars->f34[i] = (i & 1) ? &tether_beam_odd_record_preset : &tether_beam_even_record_preset;
        init_draw_pair(vars->spark_records[i], tether_beam_spark_colors, D_002215F8, vars->f34[i]);
    }
}
