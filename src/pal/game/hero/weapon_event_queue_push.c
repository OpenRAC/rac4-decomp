/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Data {
    s16 item;
    u8 slot;
    u8 kind;
    u8 variant;
    u8 pad5[3];
    s32 time;
    s32 owner;
    u8 pad10[0x18];
} Data;

typedef struct Event {
    u8 item;
    u8 source;
    u8 slot;
    u8 kind;
    s32 time;
    u8 pad8[0x18];
    struct Event *next;
    Data data;
    s32 pad4C;
} Event;

typedef struct Queue {
    u8 pad0[0x20];
    u8 count;
    u8 pad21[0xB];
    Event *first;
    Event events[32];
} Queue;

typedef struct Moby {
    u8 pad0[0xBC];
    s16 classId;
} Moby;

typedef struct Item {
    u8 pad0[0x20];
    s16 classId;
    u8 pad22[0x7E];
    void (*fire)(Moby *, Data *);
    u8 padA4[0xC];
} __attribute__((aligned(16))) Item;

typedef struct Player {
    u8 pad0[0x568];
    s32 frame;
} Player;

typedef struct OnlineSessionState {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x20C];
    s32 time;
    u8 pad21C[0x3C];
    s32 offline;
    u8 pad25C[0x59C];
    u8 channel;
} OnlineSessionState;

typedef struct NetAppMessageTypes {
    u8 pad0[0x38];
    s32 weapon_event;
} NetAppMessageTypes;

extern OnlineSessionState online_session_state_pal;
extern NetAppMessageTypes net_app_message_types;
extern s32 is_online_game;
extern s32 object_id_none;
extern s32 weapon_get_level_pal(Queue *, s32);
extern Item *weapon_def_get_pal(s32, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

s32 weapon_event_queue_push(Queue *queue, u8 kind, Player *player, s32 local, s32 time, u8 source, s16 item, u8 slot, Moby *moby, Data *data) STACK_ARGS;

/* The number of the queued event that is like this one, or 0. */
static inline s32 find_event(Queue *queue, Event *event)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (queue->events[i].slot == 0xFF) {
            continue;
        }
        if (queue->events[i].time <= 0) {
            continue;
        }
        if (queue->events[i].source != event->source) {
            continue;
        }
        if (queue->events[i].item != event->item) {
            continue;
        }
        if (queue->events[i].kind == event->kind) {
            return i;
        }
    }
    return 0;
}

/* Puts an event into the source's queue, in the order of time. A local one is first completed by the item's own function and sent to
 * the other consoles; for another the given data is copied. Returns 1 when the event went in. */
s32 weapon_event_queue_push(Queue *queue, u8 kind, Player *player, s32 local, s32 time, u8 source, s16 item, u8 slot, Moby *moby, Data *data)
{
    s32 i;
    Event fresh;

    if (queue->count < 32) {
        if (time == -1) {
            time = online_session_state_pal.time + (s32)((f32)player->frame * 20.0f);
        }
        fresh.time = time;
        fresh.item = item;
        fresh.slot = slot;
        fresh.kind = kind;
        fresh.source = source;
        fresh.next = 0;
        if (is_online_game != 1 && find_event(queue, &fresh)) {
            return 0;
        }
        for (i = 0; i < 32; i++) {
            if (queue->events[i].slot == 0xFF) {
                Event *event = &queue->events[i];
                Event *before;

                event->time = fresh.time;
                event->item = fresh.item;
                event->source = fresh.source;
                event->slot = fresh.slot;
                event->kind = fresh.kind;
                event->next = 0;
                if (local) {
                    Data message;
                    Item info;

                    message.time = event->time;
                    message.item = event->item;
                    message.kind = event->kind;
                    message.slot = source;
                    message.owner = object_id_none;
                    message.variant = weapon_get_level_pal(queue, event->item);
                    info = *weapon_def_get_pal(event->item, 0);
                    if (info.fire && moby && info.classId == moby->classId) {
                        info.fire(moby, &message);
                        event->time = message.time;
                    }
                    event->data = message;
                    if (event->time != -1) {
                        if (online_session_state_pal.offline == 0) {
                            dme_send_app(online_session_state_pal.channel, online_session_state_pal.f8, -1, net_app_message_types.weapon_event, 0x28, &message);
                        }
                    } else {
                        event->time = online_session_state_pal.time;
                        event->data.time = online_session_state_pal.time;
                    }
                } else if (data) {
                    event->data = *data;
                }
                before = queue->first;
                while (before && before->next && before->next->time < event->time) {
                    before = before->next;
                }
                if (before == 0) {
                    queue->first = event;
                    event->next = 0;
                } else {
                    event->next = before->next;
                    before->next = event;
                }
                queue->count++;
                return 1;
            }
        }
    }
    return 0;
}
