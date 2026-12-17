/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f00;
    u8 pad04[0x98];
    void *active;
} Session;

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
s32 func_01EC87E8__pal(Session *session)
{
    s32 address = 0;
    s32 extended = func_01EC78C8(session->f00);
    s32 result;
    s32 status = func_01EA9550(&address, 13);
    u8 *cursor;
    u32 i;

    if (status != 0)
        return status;
    cursor = (u8 *)address;
    func_01EA97E0(cursor, 0x24);
    func_01EA9828(cursor + 1, 10);
    cursor += 3;
    func_01EA9828(cursor, 2);
    cursor += 2;
    i = 0;
    do {
        func_01EA9828(cursor, D_001979A0[i].value);
        ++i;
        cursor += 2;
    } while (i < 2);
    func_01EA9828(cursor, 1);
    cursor += 2;
    if (extended != 0) {
        i = 0;
        do {
            func_01EA9828(cursor, D_001979A8[i].value);
            ++i;
            cursor += 2;
        } while (i < 1);
    } else {
        func_01EA9828(cursor, 0);
    }
    result = func_01EC6F70((s32)session->active, address, 13, 10000);
    if (address != 0)
        func_01EA95C0(&address);
    return result;
}
