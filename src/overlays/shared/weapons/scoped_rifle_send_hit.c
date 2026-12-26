/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0000[0x26E4];
    s32 inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    u8 f2F10;
} Player;

typedef struct {
    u8 pad00[0x10];
    vu0_q start;
    u8 pad20[0x28];
    u8 kind;
    u8 pad49[2];
    u8 sent;
    u8 pad4C[0x18];
    Player *player;
} Shot;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Shot *shot;
} Moby;

typedef struct {
    s16 kind;
    u8 from;
    u8 size;
    u8 target;
    u8 pad5[3];
    s32 time;
    s32 id;
    f32 start[3];
    f32 end[3];
} Message;

typedef struct {
    u8 pad000[8];
    s32 connection;
    u8 pad00C[0x218 - 0xC];
    s32 time;
    u8 pad21C[0x258 - 0x21C];
    s32 off;
    u8 pad25C[0x7F8 - 0x25C];
    u8 channel;
} Net;

extern Net online_session_state;
extern s32 guber_uid_none;
extern s32 scoped_rifle_hit_message_id[];
extern s32 moby_guber_uid(Moby *);
extern s32 weapon_get_level(s32, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Tells the other players what a shot has hit, and where. */
void scoped_rifle_send_hit(Moby *moby, Moby *target) {
    Shot *shot = moby->shot;
    Player *player = shot->player;
    Message message;

    message.time = online_session_state.time;
    message.kind = 5;
    message.size = 8;
    message.from = player->f2F10 | 0x40;
    if (shot->kind == 1) {
        message.from |= 0x80;
    }
    message.id = moby_guber_uid(target);
    message.target = weapon_get_level(player->inventory, 5);
    if (message.id != guber_uid_none && target != 0) {
        vec_unpack(message.end, vu0_sub_xyz(moby->position, target->position));
    } else {
        vec_unpack(message.end, moby->position);
    }
    vec_unpack(message.start, shot->start);
    if (online_session_state.off == 0) {
        dme_send_app(online_session_state.channel, online_session_state.connection, -1, scoped_rifle_hit_message_id[0], 0x28, &message);
    }
    shot->sent = 1;
}
