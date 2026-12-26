#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_005E6560();
extern void mp_widget_set_fitted_text_primary(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_L01_004E4308(void *object);
extern u8 remaining_counter_count_live(void *arg0);
extern s32 challenge_check_result(u8 *object);
extern s32 func_L01_00585D40(void *arg0);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s32 current_level;
extern u32 play_time_frames;
extern s32 current_mission;
extern s32 moby_array_short;
extern s32 moby_group_last_index_short;
extern s32 moby_group_lists_short[];

typedef struct Type1 {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x18];
    s32 f6C[1];
    s32 f70[1];
    u8 f74;
    u8 f75;
    u8 f76;
    u8 f77;
} Type1;

typedef struct Type2 {
    u16 f0;
    u32 f4;
    s32 f8;
} Type2;

typedef struct Type3 {
    u8 pad0[0x6180];
    Type2 f6180;
} Type3;

extern Type3 message_records_short[];

/* Updates the linked object's counters, reports progress over its chain of linked records and advances its state. */
void challenge_counter_update(u8 *object) {
    Type1 *linked;
    Type1 *node;
    Type3 *base;
    Type2 *p;
    s32 count;
    s32 total;
    s32 idx;
    s32 i;
    s32 j;
    s16 *ent;
    s32 r;

    linked = *(Type1 **)(object + 0xAC);
    if (func_L01_00585D40(object) != 0) {
        return;
    }
    if (object[0x20] == 0) {
        func_L01_004E4308(object);
    }
    if (object[0x20] != 1) {
        return;
    }
    linked->f75 = remaining_counter_count_live(object);
    if (linked->f74 != 0) {
        if (linked->f77 != 0) {
            mp_widget_set_fitted_text_primary(0, func_L00_005C9F50(0x34B5), linked->f75, linked->f76);
        } else {
            r = func_L00_005C9F50(0x255C);
            mp_widget_set_fitted_text_primary(0, r, linked->f76 - linked->f75, linked->f76);
        }
    } else if ((current_level == 0xE || current_level == 0x22) && current_mission == 3) {
        total = 0;
        count = 0;
        for (idx = linked->f50; idx >= 0; idx = node->f50) {
            node = *(Type1 **)(moby_array_short + (idx << 8) + 0xAC);
            for (i = 0; i < 1; i++) {
                if (node->f6C[i] != -1) {
                    total++;
                    if (func_L00_005E6560(moby_array_short + (node->f6C[i] << 8)) == 0) {
                        count++;
                    }
                }
            }

            for (j = 0; j < 1; j++) {
                if (node->f70[j] != -1) {
                    ent = (s16 *)moby_group_lists_short[node->f70[j]];
                    while ((node->f70[j] & 0xFF) != 0xFF && !(moby_group_last_index_short < node->f70[j]) && ent != 0) {
                        if (ent[-1] < 0 && ent != (s16 *)moby_group_lists_short[node->f70[j]]) {
                            break;
                        }
                        r = moby_array_short + ((*(u16 *)ent & 0x7FFF) << 8);
                        if (r == 0) {
                            break;
                        }
                        total++;
                        ent++;
                        if (func_L00_005E6560(r) == 0) {
                            count++;
                        }
                    }
                }
            }
        }
        if (count != 0) {
            mp_widget_set_fitted_text_primary(0, func_L00_005C9F50(0x376F), count, total);
        } else {
            base = message_records_short;
            if (base->f6180.f0 == 0) {
                p = &base->f6180;
                p->f0++;
                if (p->f4 < play_time_frames) {
                    p->f4 = play_time_frames;
                }
                p->f8 = p->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
            }
            mp_widget_set_fitted_text_primary(0, func_L00_005C9F50(0x34B5), linked->f75, linked->f76);
        }
    }
    if (challenge_check_result(object) != 0) {
        moby_set_state_level(object, 2, -1);
    }
}
