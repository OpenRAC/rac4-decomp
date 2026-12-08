/* cflags: @ee32-040921 -O2 -G0 */
/*
 * PAL near match. SIZE ours 460 / disc 444.
 *
 * The eligible batch kinds use a different branch tree, and the status and epilogue are placed differently.
 * Existing call sites establish all six inputs, including length and flags. The peer batch view assumes a valid handle and maintained length at most 512.
 * 0/3 checked references match at their offsets. 3/3 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC5618 nonmatching/pal/net/func_01EC5618.c --diff
 */
#include "common.h"

typedef struct {
    s32 kind;
    s32 target;
    s32 flags;
    u32 length;
    s32 count;
    u8 data[0x200];
} SessionBatch;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    u8 pad10[0xC];
    void *f1C;
    u32 f20[2];
    u32 f28[2];
    u32 f30;
    u32 f34[2];
    s32 f3C;
    u32 f40;
    s32 f44;
    s32 f48;
    u8 pad4C[0x20];
    u8 f6C[0x18];
    SessionBatch batch;
} SessionPeer;

typedef struct {
    s32 f00;
    u32 f04;
    s32 state;
    u8 pad0C[0x10];
    u32 f1C;
    u8 pad20[0x18];
    const u8 *f38;
    u32 f3C;
    u8 pad40[0x2C];
    u8 f6C;
    u8 f6D;
    u8 pad6E[0xE];
    s32 f7C;
    u8 pad80[0xC];
    u32 f8C[2];
    SessionPeer *peers[2];
    SessionPeer *active;
    u8 padA0[0x20];
} Session;

extern s32 func_01EC5618(s32 peer, s32 kind, s32 target, u8 *data, s32 size, s32 flags);
extern s32 func_01EC7920(s32 peer, void *data, s32 size, s32 kind);

extern s32 func_01EC7368(SessionPeer *peer);
extern void *func_0011A370(void *out, const void *in, u32 size);

static inline s32 isBatchable(s32 kind)
{
    return ((u32)kind - 2) < 2 || kind == 0x32 || kind == 0x33;
}

/* Append one entry to the peer's current batch and flush when the kind requires it. */
s32 func_01EC5618(s32 handle, s32 kind, s32 target, u8 *data, s32 length, s32 flags)
{
    SessionPeer *peer = (SessionPeer *)handle;
    u32 size = length;
    SessionBatch *batch;
    s32 canAppend;
    s32 setTarget;
    s32 error = 2;

    if ((data == NULL && size != 0) || size > 512)
        goto done;
    batch = &peer->batch;
    setTarget = (flags >> 7) & 1;
    if (batch->count == 0) {
        canAppend = 1;
    } else {
        canAppend = 0;
        if (isBatchable(kind) && batch->kind == kind && batch->target == target)
            canAppend = batch->length + size <= 512;
    }
    if (!canAppend) {
        error = func_01EC7368(peer);
        if (error != 0)
            goto done;
    }
    batch->flags = flags;
    batch->kind = kind;
    batch->target = target;
    func_0011A370(batch->data + batch->length, data, size);
    batch->length += size;
    ++batch->count;
    if (!isBatchable(kind))
        func_01EC7368(peer);

    if (setTarget != 0) {
        if (peer->f44 == 0 || peer->f48 == 0xFFFF)
            peer->f48 = target;
        else if (peer->f48 != target && target != 0xFFFF)
            peer->f48 = 0xFFFE;
        peer->f44 = 1;
    }
    error = 0;

done:
    return error;
}
