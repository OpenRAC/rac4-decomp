/* cflags: -fno-thread-jumps */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct WeaponEvent {
    u8 weapon;
    u8 subtype;
    u8 type;
    u8 flags;
    s32 due_time;
    u8 pad8[0x18];
    struct WeaponEvent *next;
    u8 pad24[4];
    u8 x28;
    u8 pad29[0x27];
} WeaponEvent;

typedef struct WeaponEventQueue {
    u8 pad0[0x20];
    u8 count;
    u8 pad21[0xB];
    WeaponEvent *head;
} WeaponEventQueue;

extern s32 level_game_time_pal[];
extern s32 is_online_game;

s32 weapon_event_should_hold(s32, s32, WeaponEvent *);
void weapon_remove_ammo(WeaponEventQueue *, s32, s32);
void weapon_set_level_pal(WeaponEventQueue *, s32, s32);
void copy_aligned(void *, void *, s32);

/* Takes the next due event of the given type from one weapon out of the queue, drops events of
   that type from other weapons older than 150 ticks, and copies it to out. Returns its flags, or
   0 if nothing was taken; flags 8 also costs one unit of ammo. */
// Takes the first queued message of the given type from this sender off the list (with flag set,
// only one whose flags have bit 2 or 3), dropping on the way messages of that type from other
// senders that are more than 150 ticks old. The message must be due, pass `weapon_event_should_hold` and have
// the expected sub type; it is unlinked and, for flags 8, reported. Returns its flags and copies it
// to out, or 0. Built with -fno-thread-jumps: retail's loop exit still goes through the event == 0 test
// after the loop (and takes its delay slot), where jump threading would send it straight to the
// return.
s32 weapon_event_take(WeaponEventQueue *queue, u8 type, u8 subtype, s32 flagged_only, s32 x, s32 y, s32 weapon, u8 *out) {
    WeaponEvent *event;
    WeaponEvent *prev;
    s32 event_weapon;
    u8 new_level;
    s32 ok;

    if (queue->head == 0) {
        return 0;
    }
    for (prev = 0, event = queue->head; event != 0; event = event->next) {
        if (event->type == type && event->weapon == weapon) {
            if (flagged_only == 0 || (event->flags & 0xC) != 0) {
                break;
            }
        } else if (event->type == type && event->weapon != weapon && event->due_time < level_game_time_pal[0] - 150) {
            if (prev != 0) {
                prev->next = event->next;
            } else {
                queue->head = event->next;
            }
            queue->count--;
            event->type = 0xFF;
            continue;
        }
        prev = event;
    }
    if (event == 0) {
        goto fail;
    }
    ok = event->due_time <= level_game_time_pal[0];
    if (ok == 0) {
        goto fail;
    }
    if (weapon_event_should_hold(x, y, event) != 0) {
        goto fail;
    }
    if (event->subtype != subtype) {
        goto fail;
    }
    if (prev != 0) {
        prev->next = event->next;
    } else {
        queue->head = event->next;
    }
    queue->count--;
    event->type = 0xFF;
    if (event->flags == 8) {
        event_weapon = event->weapon;
        weapon_remove_ammo(queue, event_weapon, 1);
        if (is_online_game == 1 && x == 0) {
            new_level = event->x28 % 10;
            if (new_level < 10) {
                weapon_set_level_pal(queue, event_weapon, new_level);
            }
        }
    }
    if (weapon == event->weapon) {
        goto found;
    }
fail:
    return 0;
found:
    if (out != 0) {
        copy_aligned(out, event, 0x50);
        out[2] = type;
    }
    return event->flags;
}
