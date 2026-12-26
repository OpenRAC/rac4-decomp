#include "common.h"
#include "pal/message_queue.h"
#include "object_record_lookup.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 pad, time, index;
} GroupState;
typedef struct {
    u8 pad[24];
    s32 group;
} Group;
typedef struct {
    u8 pad[32];
    u8 state, gap[15], alpha, gap2[123];
    void *data;
    u8 gap3[12];
    s16 id;
    u8 tail[66];
} Object;
typedef f32 (*Query)(Object *);
extern void message_cancel(s16, s32);
extern s32 func_L01_005DCBD0(u32);
extern s32 message_request_once_per_level(s16, s16, s32);
extern s32 message_request_if_not_shown(s16, s16, s32);
extern Object *moby_array_l04;
extern s16 *group_dialogue_member_lists[];
extern s32 game_frame_count, D_L04_00222860, current_challenge_id_l04, D_L04_0021EAE4;
extern Type001F1480 player_action_records[];

/* Update both message records when any member of the selected group is active. */
void group_dialogue_trigger_update_l04(Object *moby) {
    GroupState *vars = moby->data;
    Group *group;
    s16 *p;
    s32 id;
    Object *other;
    Query *query;
    switch (moby->state) {
    case 0:
        moby->alpha = 255;
        moby->state = 1;
        vars->time = game_frame_count;
        break;
    case 1:
        if (vars->index != -1) {
            group = moby_array_l04[vars->index].data;
            p = group_dialogue_member_lists[group->group];
            /* The high bit of the preceding tag marks the end of the group. */
            for (; (u8)(id = group->group) != 255 && id <= D_L04_00222860 && p &&
                   (p[-1] >= 0 || p == group_dialogue_member_lists[id]);
                 p++) {
                other = &moby_array_l04[*p & 0x7FFF];
                if (!other)
                    break;
                query = class_vtable_get(other->id, 20, 8);
                if (query && (*query)(other) > 0.0f) {
                    message_cancel(0x26AC, 0);
                    message_cancel(0x292A, 0);
                    updateRecord(673);
                    updateRecord(91);
                }
            }
        }
        if (current_challenge_id_l04 == 2) {
            if (func_L01_005DCBD0(0) & 8)
                vars->time = -1;
            if (current_challenge_id_l04 == 2 && vars->time != -1 && vars->time - game_frame_count > 45000)
                message_request_once_per_level(0x2F92, 0x668, 2);
        }
        if (D_L04_0021EAE4 && (!player_action_records[3].f0 || play_time_frames - player_action_records[3].f4 > 180000))
            message_request_if_not_shown(0x2F9C, 0x672, 2);
        break;
    }
}
