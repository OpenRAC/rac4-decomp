#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 guber_type7_channel = 0;
extern s32 object_id_none;
extern u32 guber_make_next_id(s32 index, s32 id);
extern void *guber_event_create(int *arg0, int arg1, int arg2, int arg3);
extern void guber_event_write(u8 *arg0, s32 arg1, s32 arg2);

/* Announces a new spawned type-7 guber: reserves a UID and queues event 0 carrying it, the moby
   class, the flags and a parent UID (the default when none is given). Returns the UID and, if
   asked, the event. */
s32 guber_type7_spawn_event(s16 class_id, s16 flags, s32 *event_out, s32 *parent_uid) {
    s32 uid;
    s32 uid_value;
    u8 *event;
    s16 half[8];
    s32 parent;
    s32 parent_value;

    uid = guber_make_next_id(6, -1);
    event = guber_event_create((int *)guber_type7_channel, 0, 0, 0xFA);
    parent = object_id_none;
    if (parent_uid != 0) {
        parent = *parent_uid;
    }
    uid_value = uid;
    guber_event_write(event, (s32)&uid_value, 4);
    half[0] = class_id;
    guber_event_write(event, (s32)half, 2);
    half[0] = flags;
    guber_event_write(event, (s32)half, 2);
    parent_value = parent;
    guber_event_write(event, (s32)&parent_value, 4);
    if (event_out != 0) {
        *event_out = (s32)event;
    }
    return uid;
}
