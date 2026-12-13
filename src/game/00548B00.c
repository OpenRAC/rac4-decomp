/* cflags: -fno-thread-jumps */
#include "common.h"

typedef struct Msg {
    u8 who;
    u8 sub;
    u8 type;
    u8 flags;
    s32 time;
    u8 pad8[0x18];
    struct Msg *next;
    u8 pad24[4];
    u8 x28;
    u8 pad29[0x27];
} Msg;

typedef struct MsgList {
    u8 pad0[0x20];
    u8 count;
    u8 pad21[0xB];
    Msg *head;
} MsgList;

extern s32 D_00172378[];
extern s32 D_0021EDD4;

s32 func_00548A10(s32, s32, Msg *);
void func_00547FF8(MsgList *, s32, s32);
void func_00547C90(MsgList *, s32, s32);
void func_00453718(void *, void *, s32);

// Takes the first queued message of the given type from this sender off the list (with flag set,
// only one whose flags have bit 2 or 3), dropping on the way messages of that type from other
// senders that are more than 150 ticks old. The message must be due, pass func_00548A10 and have
// the expected sub type; it is unlinked and, for flags 8, reported. Returns its flags and copies it
// to out, or 0. Built with -fno-thread-jumps: retail's loop exit still goes through the e == 0 test
// after the loop (and takes its delay slot), where jump threading would send it straight to the
// return.
s32 func_00548B00(MsgList *l, u8 type, u8 sub, s32 flag, s32 x, s32 y, s32 who, u8 *out) {
    Msg *e;
    Msg *prev;
    s32 w;
    u8 r;
    s32 ok;

    if (l->head == 0) {
        return 0;
    }
    for (prev = 0, e = l->head; e != 0; e = e->next) {
        if (e->type == type && e->who == who) {
            if (flag == 0 || (e->flags & 0xC) != 0) {
                break;
            }
        } else if (e->type == type && e->who != who && e->time < D_00172378[0] - 150) {
            if (prev != 0) {
                prev->next = e->next;
            } else {
                l->head = e->next;
            }
            l->count--;
            e->type = 0xFF;
            continue;
        }
        prev = e;
    }
    if (e == 0) {
        goto fail;
    }
    ok = e->time <= D_00172378[0];
    if (ok == 0) {
        goto fail;
    }
    if (func_00548A10(x, y, e) != 0) {
        goto fail;
    }
    if (e->sub != sub) {
        goto fail;
    }
    if (prev != 0) {
        prev->next = e->next;
    } else {
        l->head = e->next;
    }
    l->count--;
    e->type = 0xFF;
    if (e->flags == 8) {
        w = e->who;
        func_00547FF8(l, w, 1);
        if (D_0021EDD4 == 1 && x == 0) {
            r = e->x28 % 10;
            if (r < 10) {
                func_00547C90(l, w, r);
            }
        }
    }
    if (who == e->who) {
        goto found;
    }
fail:
    return 0;
found:
    if (out != 0) {
        func_00453718(out, e, 0x50);
        out[2] = type;
    }
    return e->flags;
}
