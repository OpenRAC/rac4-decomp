#include "common.h"
#include "pal/global_002234A4.h"

typedef struct Blob {
    s32 w[0x40];
} Blob;

typedef struct Entry {
    char name[0x20];
    s32 x20;
    Blob data;
} Entry;

typedef struct Entries {
    Entry e[10];
} Entries;

typedef struct State {
    u8 pad0[0x11];
    u8 x11;
    u8 x12;
    u8 pad13[0x18 - 0x13];
    s32 x18;
    s32 x1C;
    u8 pad20[0x428 - 0x20];
    s32 savedCount;
    Entries saved;
    s32 count;
    Entries cur;
} State;

typedef struct Ctx {
    u8 pad0[0x10];
    s32 result;
    s32 previousResult;
    u8 pad18[0x48 - 0x18];
    State *state;
} Ctx;

typedef struct Reply {
    u8 pad0[0x18];
    s32 status;
    s32 x1C;
    char name[0x20];
    Blob data;
    s32 x140;
    u8 last;
} Reply;

extern void func_L00_005C1758(s32, s32, s32);

// Network reply callback on D_002234A4->state: status 0 appends an entry (count +0xF94, entries +0xF98) and, when the flag at +0x144 is 1, copies the list to +0x42C; status 1 sets +0x11, copies +0x1C to +0x18 and clears the saved count; -0x3DF/-0x3D1 store result 0x3F, other negative statuses 0x39.
void func_L00_00774850(Reply *reply) {
    Ctx *c = D_002234A4;
    State *st = c->state;
    s32 v = reply->status;
    Entry *e;

    if (v == 0) {
        e = &st->cur.e[st->count++];
        e->x20 = reply->x1C;
        func_L00_005C1758((s32)e, (s32)reply->name, 0x20);
        e->data = reply->data;
        if (reply->last == 1) {
            st->saved = st->cur;
            st->x11 = 1;
            st->savedCount = st->count;
            st->x18 = st->x1C;
            st->x12 = 0;
        }
    } else if (v == 1) {
        st->x11 = 1;
        st->x18 = st->x1C;
        st->x12 = 0;
        st->savedCount = 0;
    } else {
        if (v == -0x3DF || v == -0x3D1) {
            st->x11 = 0;
            v = 0x3F;
        } else if (v < 0) {
            st->x11 = 0;
            v = 0x39;
        } else {
            return;
        }
        st->x12 = 0;
        st->savedCount = 0;
        c->result = v;
        if (c->previousResult == 0) {
            c->previousResult = v;
        }
    }
}
