/* cflags: @ee32-040921 -O2 -G0 */
/*
 * PAL near match. BYTES 98/324 (43 words differ).
 *
 * The return-status copy and the loop's table cursor and destination registers differ.
 * The capability tables remain external. The PAL caller supplies an identifier to 01EC78C8, although the existing mapped definition declares no parameters.
 * 9/13 checked references match at their offsets. 4/4 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC87E8 nonmatching/pal/net/func_01EC87E8.c --diff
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

typedef struct {
    u16 value;
    u16 f02;
} Capability;

extern const Capability D_001979A0[];
extern const Capability D_001979A8[];
extern s32 func_01EC78C8(s32 session);
extern s32 func_01EA9550(s32 *buffer, s64 size);
extern s32 func_01EA95C0(s32 *buffer);
extern s32 func_01EA97E0(u8 *buffer, s32 value);
extern s32 func_01EA9828(u8 *buffer, s32 value);
extern s32 func_01EC6F70(s32 peer, s32 buffer, s32 size, u32 timeout);

/* Emit the capability record for the current session. */
s32 func_01EC87E8(Session *session)
{
    s32 address = 0;
    s32 extended = func_01EC78C8(session->f00);
    s32 result = func_01EA9550(&address, 13);
    if (result == 0) {
        u8 *cursor = (u8 *)address;
        u8 *fields;
        const Capability *entry;
        u32 i;

        func_01EA97E0(cursor, 0x24);
        func_01EA9828(cursor + 1, 10);
        cursor += 3;
        func_01EA9828(cursor, 2);
        fields = cursor + 2;
        entry = D_001979A0;
        i = 0;
        do {
            func_01EA9828(fields, entry->value);
            ++i;
            fields += 2;
            ++entry;
        } while (i < 2);

        func_01EA9828(fields, 1);
        cursor = fields + 2;
        if (extended != 0) {
            fields = cursor;
            entry = D_001979A8;
            i = 0;
            do {
                func_01EA9828(fields, entry->value);
                ++i;
                fields += 2;
                ++entry;
            } while (i == 0);
        } else {
            func_01EA9828(cursor, 0);
        }
        result = func_01EC6F70((s32)session->active, address, 13, 10000);
        if (address != 0)
            func_01EA95C0(&address);
    }
    return result;
}
