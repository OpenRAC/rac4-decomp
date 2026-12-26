#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u16 count;
    u8 pad2[2];
    u32 last_time;
    u32 level_mask;
} SaveMessageRecord;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x1B0];
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
    u8 pad1D0[4];
    s32 f1D4;
    u8 pad1D8[0xC];
    s32 f1E4;
} State;

extern s32 func_005D6FC8(void);
extern void func_L00_005AF8B8(s32);
extern void func_L00_005AF9E8(void);
extern s32 func_L00_005C8308(s32, s32, s32);
extern s32 func_L00_005CAA20(s32);
extern s32 func_L00_005CAB40(s32);
extern void screen_texture_draw(s32 idx, s32 x, s32 y, s32 w, s32 h, s32 alpha);
extern void func_L00_005CAF90(f32, f32, f32, f32, s32, s32, s32, f32);
extern s32 func_L00_005F5068(s32, s32, s32, u32, u32);
extern void func_L00_00679210(s32, u64, s32);

extern u8 D_0021DD2C;
extern s32 game_state;
extern s32 queued_game_state;
extern s32 frame_counter;
extern u8 D_001711BE[];
extern u8 *first_player_pad;
extern State memcard_state_short;
extern s32 save_indicator_frames;
extern SaveMessageRecord message_records_short[];
extern u32 play_time_frames;
extern s32 current_level;
extern s32 level_frame_count;

static __inline__ void updateRecord(s32 record) {
    SaveMessageRecord *base = message_records_short;
    SaveMessageRecord *rec = base + record;
    u32 current;

    if (rec->count <= 0xFFFE) rec->count++;
    current = play_time_frames;
    if (rec->last_time < current) rec->last_time = current;
    rec->level_mask = rec->level_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Shows a pending message, then handles a timed spinning icon drawn over the screen while a save
   is probably in progress; the first time it also shows a popup and records that it was shown.
   Returns the message call's result in one branch only. */
s32 save_indicator_update(void) {
    s32 period;
    f32 size;
    f32 angle;

    if (D_0021DD2C != 0) {
        if (game_state != 0) {
            return;
        }
        if (queued_game_state != -2) {
            return;
        }
        if (frame_counter < 2) {
            return;
        }
        if (D_001711BE[0] != 0) {
            return;
        }
        if (first_player_pad[0x550] != 0) {
            s32 message_result = func_L00_005C8308(0x1758, 2, 0);
            D_0021DD2C = 0;
            return message_result;
        }
        func_L00_005C8308(0x194, 2, 0);
        D_0021DD2C = 0;
        return;
    }
    if ((u32)(memcard_state_short.f1C4 - 0xF) >= 2 && memcard_state_short.f1CC != 0xF && save_indicator_frames == 0) {
        return;
    }
    if (memcard_state_short.f1D4 != 0 || memcard_state_short.f10 != 0) {
        memcard_state_short.f1E4 = 0;
        save_indicator_frames = 0;
        return;
    }
    if (save_indicator_frames == -1) {
        if (game_state == 0) {
            updateRecord(2035);
            save_indicator_frames = 0;
        }
        return;
    }
    if (game_state == 0 && message_records_short[2035].count == 0) {
        func_L00_005F5068(4, 1, 2, 0, 0);
        save_indicator_frames = -1;
        return;
    }
    if ((u32)(memcard_state_short.f1C4 - 0xF) < 2 || memcard_state_short.f1CC == 0xF) {
        save_indicator_frames = 0x1E;
    } else {
        save_indicator_frames = save_indicator_frames - 1;
    }
    period = 55;
    func_L00_005AF8B8(0);
    size = 272.0f;
    func_L00_00679210(0x47, 0x2004B, 0);
    screen_texture_draw(func_L00_005CAA20(0x7531), 0x1A9, 0xFA, 0x40, 0x40, 0x80);
    angle = (f32)(level_frame_count % period) * -6.2831855f / (f32)period;
    func_L00_005CAF90(7312.0f, 4512.0f, size, size, 0x40, 0x40,
                      func_L00_005CAB40(func_L00_005CAA20(0x7532)), angle);
    func_L00_005AF9E8();
    if (func_005D6FC8() == 3) {
        save_indicator_frames = 0;
    }
}
