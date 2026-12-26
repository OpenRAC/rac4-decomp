/* cflags: -G16 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 sector;
    s32 size;
} Entry;

typedef struct {
    u8 pad0[0xCBB4];
    s32 base;
    u8 padCBB8[0xCBC8 - 0xCBB8];
    s32 index_sector;
    s32 index_size;
    u8 padCBD0[0xD010 - 0xCBD0];
    Entry entries[128];
} Disc;

typedef struct {
    s32 id;
    u8 pad4[0x14];
    u8 kind;
    u8 pad19[7];
} Item;

typedef struct {
    u8 pad0[0xAC];
    s32 end;
} Heap;

extern Disc disc_file_table;
extern u32 D_001D229C[];
extern u8 memory_layout[];

typedef struct {
    s32 step;
    s32 index;
    s32 end;
    s32 data;
} Loading;

extern Loading level_file_load_state;
extern s32 level_file_load_wait_frames;
extern s32 disc_spindle_control_before_retry;
extern s32 challenge_load_file_id;
extern struct {
    s32 kind;
} challenge_load_chunk;
extern s32 loading_challenge_id;
extern s32 disc_read_spindle_control;
extern s32 current_level;
extern s32 requested_challenge_id;

extern s32 snd_dispatch_callbacks(void);
extern void disc_read_wait(s32);
extern s32 disc_read_is_busy(void);
extern void disc_read_cancel(void);
extern s32 disc_read_start(s32, s32, s32, s32, s32, s32, s32);
extern void fill_words(s32, s32, s32);
extern void challenge_progress_refresh(void);
extern s32 challenge_pick_next(void);
extern s32 func_00461430(void);
extern void sound_bank_prepare_level_load(void);
extern void sound_online_bank_load_start(void);

/* Whether a level is one of the online levels. */
static inline u8 is_online_level(s32 level) {
    s32 online = 0;

    if (level == 0 || level >= 40) {
        online = 1;
    }
    return online;
}

/* Runs one step of the loading sequence that reads the level's file index and data; returns 1 when it is finished. */
s32 level_file_load_update(void) {
    s32 i;
    s32 largest;
    s32 size;

    snd_dispatch_callbacks();
    disc_read_wait(0);
    if (disc_read_is_busy() != 0) {
        level_file_load_wait_frames++;
        if (disc_read_spindle_control == 1 && level_file_load_wait_frames > 0x2D0) {
            disc_spindle_control_before_retry = disc_read_spindle_control;
            disc_read_spindle_control = 0;
            if (level_file_load_state.step < 3)
                level_file_load_state.step--;
            disc_read_cancel();
        }
        return 0;
    }
    switch (level_file_load_state.step) {
    case 0:
        largest = 0;
        challenge_load_file_id = 0;
        challenge_load_chunk.kind = 0;
        for (i = 0; i < 128; i++) {
            s32 bytes = disc_file_table.entries[i].size << 11;

            if (largest < bytes) {
                largest = bytes;
            }
        }
        level_file_load_state.end = ((Heap *)memory_layout)->end - 0x100;
        fill_words(level_file_load_state.end, 0, 0x100);
        size = (largest + 0xFF) & ~0xFF;
        level_file_load_state.data = level_file_load_state.end - size;
        fill_words(level_file_load_state.data, 0, size);
        size = ((disc_file_table.index_size << 11) + 0xFFF) & ~0xFFF;
        level_file_load_state.index = level_file_load_state.data - size;
        disc_read_wait(1);
        disc_read_start(0, level_file_load_state.index, disc_file_table.index_sector + disc_file_table.base, disc_file_table.index_size, 0, 0, 0);
        level_file_load_state.step++;
        break;
    case 1:
        if (!is_online_level(current_level)) {
            u8 *block;

            challenge_progress_refresh();
            loading_challenge_id = challenge_pick_next();
            if (loading_challenge_id == -1)
                loading_challenge_id = requested_challenge_id;
            requested_challenge_id = -1;
            block = 0;
            challenge_load_file_id = -1;
            challenge_load_chunk.kind = 0;
            if (func_00461430() == 0) {
                block = (u8 *)(level_file_load_state.index + *(s32 *)level_file_load_state.index);
                challenge_load_file_id = *(s32 *)(block + 0x800);
            }
            if (block != 0 && loading_challenge_id != -1) {
                Item *item = (Item *)block + loading_challenge_id;

                challenge_load_chunk.kind = item->kind;
                challenge_load_file_id = item->id;
            }
            if (challenge_load_file_id >= 0) {
                disc_read_wait(1);
                disc_read_start(0, level_file_load_state.data, disc_file_table.entries[challenge_load_file_id].sector + disc_file_table.base,
                              disc_file_table.entries[challenge_load_file_id].size, 0, 0, 0);
            }
        }
        level_file_load_state.step++;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        level_file_load_state.step = 8;
        break;
    case 8:
        sound_bank_prepare_level_load();
        if (is_online_level(current_level))
            sound_online_bank_load_start();
        else
            disc_read_start(1, challenge_load_file_id, 0, 0, 0, 0, 0);
        level_file_load_state.step++;
        break;
    case 9:
        if (is_online_level(current_level)) {
            snd_dispatch_callbacks();
            if (D_001D229C[0] != 0xFFFFFFFF)
                level_file_load_state.step++;
        } else {
            level_file_load_state.step++;
        }
        break;
    case 10:
        return 1;
    }
    return 0;
}
