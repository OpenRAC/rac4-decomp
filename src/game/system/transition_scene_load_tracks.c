#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { s32 off; s32 sz; } SceneTrackRef;
typedef struct { u8 pad0[0xA8]; s32 compressed_data; s32 data; u8 padB0[0x30]; s32 track_data[0x44]; } LevelLoadState;
typedef struct { u8 pad0[8]; s32 entries_offset; u8 pad1[0x60]; s32 tbl[1]; } ScenePack;
typedef struct { u8 pad0[0xC]; s32 packet_buffer_a; s32 packet_buffer_b; u8 pad14[0xC]; ScenePack *scene_pack; } MemoryLayout;
extern LevelLoadState level_load_state;
extern MemoryLayout memory_layout;
extern s32 packet_buffer_size;
extern void fill_words();

/* Clears the scene state, sets its two buffer pointers and fills its table of up to 0x44 data
   pointers from entry a of the loaded pack. From rac3-decomp's func_003BC698. */
void transition_scene_load_tracks(s32 scene_index) {
    ScenePack *header;
    u8 *entry;
    SceneTrackRef *p;
    s32 i;
    s32 data_base;
    s32 heap_offset;
    MemoryLayout *s;
    fill_words(&level_load_state, 0, 0x230);
    heap_offset = packet_buffer_size;
    s = &memory_layout;
    level_load_state.data = s->packet_buffer_a + heap_offset;
    level_load_state.compressed_data = s->packet_buffer_b + heap_offset;
    header = s->scene_pack;
    entry = (u8 *)header + header->entries_offset + header->tbl[scene_index];
    data_base = (s32)entry + 0x800;
    p = (SceneTrackRef *)entry;
    for (i = 0; i < 0x44 && p->sz != 0; i++, p++) {
        level_load_state.track_data[i] = data_base + p->off;
    }
}
