/* cflags: -ffast-math */
#include "common.h"
#include "pal/render_context.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xB];
    u8 hidden;
} DrawRecord;

typedef struct {
    s32 period;
    s32 offset;
    s32 mode;
    u8 pad0C[4];
    DrawRecord *records[0x20];
    f32 phaseScale;
    f32 gain;
    f32 bias;
    f32 lower;
    f32 upper;
    s32 count;
} DrawRecordSet;

extern s32 game_frame_count;
extern f32 waveform_sample(void *context, s32 mode, f32 phase);

// Draws every visible record of the set with a scale taken from its phase in the period, clamped to [lower, upper].
void ribbon_group_update_pulse(PalDrawContext *context, DrawRecordSet *set, const PalDrawParameters *parameters)
{
    s32 i;
    s32 step = set->period / set->count;
    s32 value;
    f32 scale;

    for (i = 0; i < set->count; i++) {
        DrawRecord *record = set->records[i];
        if (record->hidden == 0) {
            value = (game_frame_count + set->offset + i * step) % set->period;
            scale = waveform_sample(context, set->mode,
                                  (f32)value / (f32)set->period * set->phaseScale);
            scale = scale * set->gain + set->bias;
            scale = scale > set->upper ? set->upper : scale;
            scale = scale < set->lower ? set->lower : scale;
            ribbon_draw(context, record, 0, parameters, scale);
        }
    }
}
