/* cflags: -fno-thread-jumps */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct WeaponEvent {
    u8 who;
    u8 sub;
    u8 type;
    u8 flags;
    s32 time;
    u8 pad8[0x18];
    struct WeaponEvent *next;
    u8 pad24[4];
    u8 x28;
    u8 pad29[0x27];
} WeaponEvent;

typedef struct MsgList {
    u8 pad0[0x20];
    u8 count;
    u8 pad21[0xB];
    WeaponEvent *head;
} MsgList;

extern s32 level_game_time[];

s32 weapon_event_should_hold(s32, s32, WeaponEvent *);
void copy_aligned(void *, void *, s32);

/* Looks for the first queued message of the given type (with flag set, only one whose flags have
   bit 2 or 3), leaving it on the list. It must be due, pass `weapon_event_should_hold` and come from the given
   sender; it is copied to out. Returns its flags, or 0. */
s32 weapon_event_peek(MsgList *l, u8 type, s32 flag, s32 x, s32 y, s32 who, u8 *out) {
    WeaponEvent *e;
    s32 ok;

    if (l->head == 0) {
        goto fail;
    }
    for (e = l->head; e != 0; e = e->next) {
        if (e->type == type) {
            if (flag == 0 || (e->flags & 0xC) != 0) {
                break;
            }
        }
    }
    if (e == 0) {
        goto fail;
    }
    ok = e->time <= level_game_time[0];
    if (ok == 0) {
        goto fail;
    }
    if (weapon_event_should_hold(x, y, e) != 0) {
        goto fail;
    }
    if (who == e->who) {
        goto found;
    }
fail:
    return 0;
found:
    if (out != 0) {
        copy_aligned(out, e, 0x50);
        out[2] = type;
    }
    return e->flags;
}
