#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 p0[0x14];
    s32 f14;
    s32 *f18;
    s32 data;
} SceneBlockData;

typedef struct {
    s32 class_id;
    s32 data_offset;
    u8 p8[0x8];
    SceneBlockData moby_data;
} SceneMobyBlock;

typedef struct {
    s16 frame_count;
    s16 moby_count;
    s16 f4;
    s16 f6;
    s16 f8;
    u8 pA[0x2];
    s32 camera_offset;
    u128 f10[4];
    s32 f50[1];
} SceneHeader;

typedef struct {
    u8 p0[0x6];
    u8 f6;
} MobyClass;

typedef struct {
    u8 p0[0x24];
    MobyClass *moby_class;
    u8 p28[0xA];
    s16 f32;
    u16 mode_bits;
    u8 p36[0x2];
    u64 color;
    void *pvars;
    u8 p44[0x20];
    u8 f64;
    u8 f65;
    u8 f66;
    u8 p67[0x31];
    s32 f98;
    u8 p9C[0x10];
    void *fAC;
    u8 pB0[0x4];
    s16 fB4;
} Object_464648;

typedef struct {
    u8 p0[0x38];
    u64 color;
} Moby;

typedef struct {
    u8 p0[0x2EF0];
    Moby *moby;
} Hero;

typedef struct {
    u8 p0[0x78];
    s32 camera_frame;
    u8 p7C[0x4];
    s16 frame_count;
    u8 p82[0x2];
    s16 moby_count;
    u8 p86[0x2];
    s16 f88;
    u8 p8A[0xA];
    u8 *camera_keys;
    u8 p98[0x10];
    void *compressed_data;
    SceneHeader *data;
    u8 pB0[0x1C];
    s16 fCC;
    s16 fCE;
    u8 pD0[0x120];
    Object_464648 *mobys[1];
} LevelLoadState;

extern s32 D_001170D0[];
extern LevelLoadState level_load_state;
extern u128 level_header_colors[];
extern Hero *hero_list[];
u8 level_color_reload_skip_count = 0;
extern void vif0_send_chain_once(const void *packet);
extern u32 file_decompress_from_disc_buffer(const void *, void *);
extern Object_464648 *moby_spawn_pal(s32 classId, s32 flags);

/* Load the current level header: copy its counters and colours and spawn one object per block. */
void level_header_load(void)
{
    LevelLoadState *state = &level_load_state;
    SceneHeader *header;
    s32 i;

    vif0_send_chain_once(D_001170D0);
    file_decompress_from_disc_buffer(state->compressed_data, state->data);
    header = state->data;
    state->camera_frame = 0;
    state->frame_count = header->frame_count;
    state->moby_count = header->moby_count;
    state->f88 = header->f8;
    state->camera_keys = (u8 *)header + header->camera_offset;
    if (header->f4 != 0) {
        if (header->f6 < 7) {
            header->f4 += 5;
        }
        header->f4++;
        header->f6++;
        state->fCC = header->f4;
        state->fCE = header->f6;
    }
    if (level_color_reload_skip_count == 0) {
        level_header_colors[0] = header->f10[0];
        level_header_colors[1] = header->f10[1];
        level_header_colors[2] = header->f10[2];
        level_header_colors[3] = header->f10[3];
    } else {
        level_color_reload_skip_count--;
    }
    for (i = 0; i < level_load_state.moby_count; i++) {
        SceneMobyBlock *block = (SceneMobyBlock *)((u8 *)header + ((s32 *)header)[i + 0x14]);
        SceneBlockData *sub = &block->moby_data;
        Object_464648 *object;
        if (sub->f18 != 0) {
            *sub->f18 = 0;
        }
        sub->f14 = 0;
        sub->data = (s32)sub + sub->data;
        object = level_load_state.mobys[i];
        if (object == 0) {
            object = moby_spawn_pal(block->class_id, 0);
            object->f32 = 0x1FF;
            object->mode_bits |= 6;
            object->f64 = 0xFF;
            object->f65 = 0xFF;
            object->f98 = 0;
            object->fB4 = 0;
            if (hero_list[0] == 0 || hero_list[0]->moby == 0) {
                object->color = 0x38383800000000;
            } else {
                object->color = hero_list[0]->moby->color;
            }
            if (object->moby_class->f6 != 0) {
                object->f66 = 0x18;
            }
            level_load_state.mobys[i] = object;
        }
        object->fAC = (u8 *)header + block->data_offset;
        object->pvars = sub;
    }
}
