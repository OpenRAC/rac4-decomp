#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 rating_words[6];
} Info;

typedef struct {
    vu0_q position;
    f32 rotation[3];
    u32 created_time;
    u8 pad20[0x14];
    s32 account_id;
    s32 object_uid;
    s32 body_type;
    s32 team;
    f32 health;
    s32 weapon_id;
    s32 f4C;
    s32 f50;
    s32 player_id;
    s32 invert_pitch_settings[3];
    s32 invert_yaw_settings[3];
    s32 camera_turn_speed[3];
    Info skill_ratings;
    u8 f94[32];
    s32 fB4;
    s16 fB8;
    s16 camera_mode;
    u8 padBC[4];
} Request;

typedef struct {
    s32 owner_client;
    Request *create_data;
    s16 f8;
    s16 fA;
    u8 padC[0xAD0 - 0xC];
} Slot;

typedef struct {
    u8 pad0[0x1C];
    Request *player_data;
} Object;

typedef struct {
    u8 pad0[0x10];
    s32 local_client_id;
    u8 pad14[0x20];
    s32 account_id;
    u8 pad38[0x12C];
    Info skill_ratings;
    u8 pad17C[0x9C];
    u32 server_time;
    u8 pad21C[0x3C];
    s32 local_match;
} Game;

typedef struct {
    u8 pad0[0xA8];
    u8 camera_mode[10];
} Options;

extern Slot net_player_records[];
extern Request local_player_create_requests[];
extern Game online_session_state;
extern Options game_settings;
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];
extern s32 camera_turn_speed_setting[][10];
extern s32 current_level;
extern char str_t_nw_player_data[];
extern s32 net_player_data_class;
extern void libc_memset(void *, s32, s32);
extern s32 net_make_unique_id(s32);
extern s32 net_object_create_locked(s32 *, s32, s32, s32, s32, s32, s32, Request *, void *, s32);
extern s32 net_object_get_data(Object **, s32);
extern s32 net_object_send_state_locked(s32, s32);
extern s32 net_set_local_player_object_locked(s32);

/* Fills in the request that creates a player and hands it to the network, or keeps it here when there is none; out gets
 * the player's slot. Returns 1 when the slot is taken or the network refuses. */
s32 net_create_player(s32 id, vu0_q *place, f32 *angles, s32 body_type, f32 health, s32 team, s32 weapon_id, s32 unused, Slot **out) {
    Slot *slot = &net_player_records[id];
    Request request;
    s32 handle;

    slot->f8 = 1;
    slot->fA = 1;
    if (out != 0) {
        *out = 0;
    }
    if (slot->create_data == 0) {
        Request *r = &request;
        Object *object;
        s32 i, j;

        libc_memset(r, 0, sizeof(request));
        request.account_id = online_session_state.account_id;
        request.object_uid = net_make_unique_id(0);
        request.body_type = body_type;
        request.team = team;
        request.health = health;
        request.weapon_id = weapon_id;
        request.created_time = online_session_state.server_time;
        request.position = *place;
        request.f4C = 0;
        request.f50 = 0;
        for (i = 0; i < 32; i++) {
            request.f94[i] = 0xFF;
        }
        request.fB8 = 0;
        request.camera_mode = game_settings.camera_mode[id];
        for (j = 0; j < 3; j++) {
            request.invert_pitch_settings[j] = camera_invert_pitch[j][id];
            request.invert_yaw_settings[j] = camera_invert_yaw[j][id];
            request.camera_turn_speed[j] = camera_turn_speed_setting[j][id];
        }
        request.rotation[0] = angles[0];
        request.rotation[1] = angles[1];
        request.rotation[2] = angles[2];
        request.player_id = id;
        __builtin_memcpy(&request.skill_ratings, &online_session_state.skill_ratings, sizeof(Info));
        if (online_session_state.local_match == 0) {
            if (net_object_create_locked(&handle, 1, 2, 0, 0, 0, 0, &request, str_t_nw_player_data, net_player_data_class) != 0) {
                return 1;
            }
            if (net_object_get_data(&object, handle) != 0) {
                return 1;
            }
            if (object == 0) {
                return 1;
            }
            slot->create_data = object->player_data;
            if (current_level <= 0 || (current_level >= 41 && current_level <= 80) || current_level == 0x1A0A || current_level == 0x25EC) {
                net_object_send_state_locked(-1, handle);
            }
        } else {
            local_player_create_requests[id] = request;
            slot->create_data = &local_player_create_requests[id];
        }
    } else {
        if (out != 0) {
            *out = slot;
        }
        return 1;
    }
    if (online_session_state.local_match == 0
        && (current_level <= 0 || (current_level >= 41 && current_level <= 80) || current_level == 0x1A0A || current_level == 0x25EC)) {
        net_set_local_player_object_locked(handle);
    }
    slot->owner_client = online_session_state.local_client_id;
    if (out != 0) {
        *out = slot;
    }
    return 0;
}
