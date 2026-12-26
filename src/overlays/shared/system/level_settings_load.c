#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x25C];
    s32 red;
    s32 green;
    s32 blue;
} ViewSettings;

typedef struct {
    u8 pad00[0xC];
    s32 count;
    u8 pad10[0x20 - 0x10];
    f32 centers[2][4];
    f32 sizes[8][4];
} Volumes;

typedef struct {
    u8 entries[0x400];
    s32 f400;
    s32 f404;
    s32 f408;
    s32 f40C;
    s32 f410;
    s32 f414;
} Pools;

typedef struct {
    u8 pad00[0xC];
    f32 fC;
    u8 bytes[1];
} Channel;

extern ViewSettings view_projection_state;
extern u8 level_fog_red;
extern u8 level_fog_green;
extern u8 level_fog_blue;
extern f32 level_fog_near_distance;
extern f32 level_fog_far_distance;
extern f32 level_fog_near_value;
extern f32 level_fog_far_value;
extern f32 death_height;
extern s32 D_0021E708;
extern f32 D_002222A0[2];
extern f32 D_0021E9F8[];
extern Volumes chunk_state;
extern s32 D_0021E6C0;
extern Pools level_settings_pools;
extern f32 D_00222DC0;
extern f32 D_00222D5C;
extern s32 D_00222498;
extern s32 D_00222568;
extern s32 moby_group_lists[];
extern s32 moby_pooled_group_end;
s32 D_00222E28 = 0;
s32 moby_group_index_limit = 0;
s32 D_0021E940 = 0;
s32 D_0021E944 = 0;
s32 D_0021E948 = 0;
s32 D_0021E94C = 0;
s32 D_0021E950 = 0;

extern void copy_aligned(void *, const void *, u32);
extern void view_load_fog_settings(s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void fill_words(void *, s32, s32);
extern Channel *squad_get(void);

/* Reads the level's settings: background color, light, start position, volumes, pools and the first channel's bytes. */
void level_settings_load(s32 *data) {
    s32 i;
    s32 count;
    s32 length;
    const u8 *bytes;
    Channel *channel;

    view_projection_state.red = *data++;
    view_projection_state.green = *data++;
    view_projection_state.blue = *data++;
    level_fog_red = *data++;
    level_fog_green = *data++;
    level_fog_blue = *data++;
    level_fog_near_distance = ((f32 *)data)[0];
    level_fog_far_distance = ((f32 *)data)[1];
    level_fog_near_value = ((f32 *)data)[2];
    level_fog_far_value = ((f32 *)data)[3];
    death_height = ((f32 *)data)[4];
    data += 5;
    D_0021E708 = 0;
    if (data[0] != 0) {
        vu0_q xy;
        vu0_q zw;
        D_0021E708 = 1;
        xy = vu0_load_pair(data[1], data[2]);
        zw = vu0_load_pair(data[3], D_0021E9F8[0]);
        *(vu0_q *)D_002222A0 = vu0_join(xy, zw);
    }
    data += 12;
    chunk_state.count = 0;
    if (data[3] != 0) {
        f32 *center;
        f32 *size;
        s32 i;
        chunk_state.count = data[3];
        center = chunk_state.centers[0];
        size = chunk_state.sizes[0];
        for (i = 0; i < chunk_state.count; i++) {
            f32 x;
            f32 y;
            f32 z;
            f32 w;
            f32 h;
            f32 d;

            x = ((f32 *)data)[0];
            y = ((f32 *)data)[1];
            z = ((f32 *)data)[2];
            center[0] = x;
            center[1] = y;
            center[2] = z;
            center[3] = 0.0f;
            w = ((f32 *)data)[4];
            h = ((f32 *)data)[5];
            d = ((f32 *)data)[6];
            size[0] = w;
            size[1] = h;
            size[2] = d;
            size[3] = 0.0f;
            size += 4;
            center += 4;
            data += 8;
        }
    } else {
        data += 8;
    }
    D_0021E6C0 = *data++;
    count = *data++;
    if (count <= 0) {
        data += 6;
    } else {
        copy_aligned(&level_settings_pools, data + 4, (count - 1) * 16);
        data += count * 4;
        level_settings_pools.f400 = *data++;
        level_settings_pools.f404 = *data++;
        level_settings_pools.f408 = *data++;
        level_settings_pools.f40C = *data++;
        level_settings_pools.f410 = *data++;
        level_settings_pools.f414 = *data++;
        if (level_settings_pools.f400 == 0) {
            level_settings_pools.f400 = 80;
        }
        if (level_settings_pools.f404 == 0) {
            level_settings_pools.f404 = 20;
        }
        if (level_settings_pools.f408 == 0) {
            level_settings_pools.f408 = 80;
        }
        if (level_settings_pools.f40C == 0) {
            level_settings_pools.f40C = 20;
        }
    }
    i = 0;
    view_load_fog_settings(0);
    D_00222DC0 = 983040.0f;
    D_00222D5C = 500.0f;
    D_00222E28 = 0x3C0;
    D_00222498 = 0x3C0;
    D_00222568 = 0x7D0000;
    gfx_set_fill_color(view_projection_state.red, view_projection_state.green, view_projection_state.blue);
    fill_words(moby_group_lists, 0, 0x440);
    moby_pooled_group_end = 0;
    moby_group_index_limit = 0;
    D_0021E940 = *data++;
    D_0021E944 = *data++;
    D_0021E948 = *data++;
    D_0021E94C = 500;
    data++;
    D_0021E950 = *data++;
    channel = squad_get();
    channel->fC = *(f32 *)data++;
    length = *data++;
    bytes = (const u8 *)data;
    for (; i < length; i++) {
        channel->bytes[i] = *bytes++;
    }
}
