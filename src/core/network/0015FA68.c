#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0[6];
} Info;

typedef struct {
    vu0_q f0;
    f32 f10[3];
    u32 f1C;
    u8 pad20[0x14];
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58[3];
    s32 f64[3];
    s32 f70[3];
    Info f7C;
    u8 f94[32];
    s32 fB4;
    s16 fB8;
    s16 fBA;
    u8 padBC[4];
} Request;

typedef struct {
    s32 f0;
    Request *f4;
    s16 f8;
    s16 fA;
    u8 padC[0xAD0 - 0xC];
} Slot;

typedef struct {
    u8 pad0[0x1C];
    Request *f1C;
} Object;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x20];
    s32 f34;
    u8 pad38[0x12C];
    Info f164;
    u8 pad17C[0x9C];
    u32 f218;
    u8 pad21C[0x3C];
    s32 f258;
} Game;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[10];
} Options;

extern Slot D_01F31380[];
extern Request D_002121A0[];
extern Game online_session_state;
extern Options D_00171D38;
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];
extern s32 camera_turn_speed_setting[][10];
extern s32 current_level;
extern char D_0021DFF8[];
extern s32 D_0021DBD4;
extern void libc_memset(void *, s32, s32);
extern s32 func_0015C6E8(s32);
extern s32 func_01EC93E8(s32 *, s32, s32, s32, s32, s32, s32, Request *, void *, s32);
extern s32 func_01EC94C0(Object **, s32);
extern s32 func_01EC96C0(s32, s32);
extern s32 func_01EC9530(s32);

/* Fills in the request that creates a player and hands it to the network, or keeps it here when there is none; out gets
 * the player's slot. Returns 1 when the slot is taken or the network refuses. */
s32 func_0015FA68(s32 id, vu0_q *place, f32 *angles, s32 kind, f32 size, s32 team, s32 skin, s32 unused, Slot **out) {
    Slot *slot = &D_01F31380[id];
    Request request;
    s32 handle;

    slot->f8 = 1;
    slot->fA = 1;
    if (out != 0) {
        *out = 0;
    }
    if (slot->f4 == 0) {
        Request *r = &request;
        Object *object;
        s32 i, j;

        libc_memset(r, 0, sizeof(request));
        request.f34 = online_session_state.f34;
        request.f38 = func_0015C6E8(0);
        request.f3C = kind;
        request.f40 = team;
        request.f44 = size;
        request.f48 = skin;
        request.f1C = online_session_state.f218;
        request.f0 = *place;
        request.f4C = 0;
        request.f50 = 0;
        for (i = 0; i < 32; i++) {
            request.f94[i] = 0xFF;
        }
        request.fB8 = 0;
        request.fBA = D_00171D38.fA8[id];
        for (j = 0; j < 3; j++) {
            request.f58[j] = camera_invert_pitch[j][id];
            request.f64[j] = camera_invert_yaw[j][id];
            request.f70[j] = camera_turn_speed_setting[j][id];
        }
        request.f10[0] = angles[0];
        request.f10[1] = angles[1];
        request.f10[2] = angles[2];
        request.f54 = id;
        __builtin_memcpy(&request.f7C, &online_session_state.f164, sizeof(Info));
        if (online_session_state.f258 == 0) {
            if (func_01EC93E8(&handle, 1, 2, 0, 0, 0, 0, &request, D_0021DFF8, D_0021DBD4) != 0) {
                return 1;
            }
            if (func_01EC94C0(&object, handle) != 0) {
                return 1;
            }
            if (object == 0) {
                return 1;
            }
            slot->f4 = object->f1C;
            if (current_level <= 0 || (current_level >= 41 && current_level <= 80) || current_level == 0x1A0A || current_level == 0x25EC) {
                func_01EC96C0(-1, handle);
            }
        } else {
            D_002121A0[id] = request;
            slot->f4 = &D_002121A0[id];
        }
    } else {
        if (out != 0) {
            *out = slot;
        }
        return 1;
    }
    if (online_session_state.f258 == 0
        && (current_level <= 0 || (current_level >= 41 && current_level <= 80) || current_level == 0x1A0A || current_level == 0x25EC)) {
        func_01EC9530(handle);
    }
    slot->f0 = online_session_state.f10;
    if (out != 0) {
        *out = slot;
    }
    return 0;
}
