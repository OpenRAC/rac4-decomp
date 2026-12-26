#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 p0[0x8C];
    u16 count;
    u8 p8E[0x12];
    u8 *source, *end;
    u8 pA8[0x14];
    u8 *buffer;
} State;
extern State level_load_state[];
typedef union {
    s32 word;
    u16 half;
} Counter;
extern Counter extra_class_stack[];
extern u32 file_decompress_from_disc_buffer(const void *, void *);
extern void memory_copy_quads_backward(void *, const void *, u32);
extern void moby_extra_class_register(s32, void *, void *, s32, s32);
/* Unpacks the loaded class bundle, moves it to the top of the buffer and registers each class it
   lists, keeping the number of classes added. */
void level_chunk_register_classes(void)
{
    u32 size = file_decompress_from_disc_buffer(level_load_state[0].buffer, level_load_state[0].source);
    u8 *bundle = (u8 *)((u32)level_load_state[0].end - size);
    s32 *record;
    s32 class_id, count_before;
    memory_copy_quads_backward(bundle, level_load_state[0].source, size);
    level_load_state[0].buffer = bundle;
    level_load_state[0].end = bundle;
    record = (s32 *)bundle;
    class_id = *record++;
    count_before = extra_class_stack[0].word;
    while (class_id >= 0) {
        s32 textures_offset = *record++;
        s32 data_offset = record[0];
        void *textures = 0;
        record += 2;
        if (textures_offset)
            textures = (void *)((u32)level_load_state[0].buffer + (u32)textures_offset);
        moby_extra_class_register(class_id, (void *)((u32)level_load_state[0].buffer + (u32)data_offset), textures, 0, 1);
        class_id = *record++;
    }
    level_load_state[0].count = extra_class_stack[0].half - count_before;
}
