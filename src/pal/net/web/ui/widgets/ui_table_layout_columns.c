/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    u8 pad00[0x10];
    f32 weight;
    f32 position;
} Entry;

typedef struct {
    u8 pad00[0x18];
    f32 base;
    u8 pad1C[8];
    f32 total;
    u8 pad28[0x8C];
    s32 count;
    u8 padB8[0x18];
    u8 *entries;
    u8 padD4[0x1C];
    u32 *indices;
} State;

void ui_table_layout_columns(State *state)
{
    s32 i = 0;
    s32 count = state->count;

    state->total = 0.0f;
    if (count > 0) {
        u8 *entries = state->entries;
        u32 *indices = state->indices;

        do {
            f32 base;
            f32 position;
            f32 weight;
            Entry *entry;

            ++i;
            base = state->base;
            position = base + state->total;
            entry = (Entry *)((*indices++ << 5) + (u32)entries);
            weight = entry->weight;
            entry->position = position;
            state->total = state->total + weight;
        } while (i < count);
    }
}
