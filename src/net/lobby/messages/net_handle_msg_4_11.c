/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 func_0011A2DC();
extern void libc_memset(void *, s32, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 D_00169D28;
extern u8 D_0016A080[];
extern s32 D_1BC91C;
extern void (*D_1BCB14)(void *, s32);
extern s32 D_21D990;

typedef struct {
    u8 f0[0x15];
    u8 pad15[3];
    s32 f18;
    s32 f1C;
    u8 f20[4];
    u8 f24[0x80];
    u8 fA4[0x80];
    u8 f124[4];
    u8 f128[0x100];
    u8 f228[4];
    u8 f22C[4];
    u8 f230[4];
    u8 f234[8];
    u8 f23C[0x80];
    u8 f2BC[0x80];
    char f33C[0x80];
    s8 f3BC;
} Rec;

/* Handler for message 0x11 of class 4: unpacks a record whose optional fields are selected by
   its flags word, merges the flags into the status word on the last message and passes the
   record to the application's callback. Returns the bytes read. */
s32 net_handle_msg_4_11(s32 x0, s32 x1, s32 x2, u8 *message)
{
    Rec record;
    u8 *cursor;

    libc_memset(&record, 0, 0x3C0);
    cursor = message;
    __builtin_memcpy(record.f0, cursor, 0x15);
    cursor += 0x15;
    __builtin_memcpy(&record.f18, cursor, 4);
    cursor += 4;
    __builtin_memcpy(&record.f1C, cursor, 4);
    cursor += 4;
    if (record.f1C & 4) {
        __builtin_memcpy(record.f20, cursor, 4);
        cursor += 4;
    }
    if (record.f1C & 8) {
        __builtin_memcpy(record.f24, cursor, 0x80);
        cursor += 0x80;
    }
    if (record.f1C & 0x10) {
        __builtin_memcpy(record.fA4, cursor, 0x80);
        cursor += 0x80;
        __builtin_memcpy(record.f124, cursor, 4);
        cursor += 4;
    }
    if (record.f1C & 0x20) {
        __builtin_memcpy(record.f128, cursor, 0x100);
        cursor += 0x100;
    }
    if (record.f1C & 0x40) {
        __builtin_memcpy(record.f228, cursor, 4);
        cursor += 4;
        __builtin_memcpy(record.f22C, cursor, 4);
        cursor += 4;
        __builtin_memcpy(record.f230, cursor, 4);
        cursor += 4;
    }
    if (record.f1C & 0x80) {
        __builtin_memcpy(record.f234, cursor, 8);
        cursor += 8;
        __builtin_memcpy(record.f23C, cursor, 0x80);
        cursor += 0x80;
    }
    if (record.f1C & 0x100) {
        __builtin_memcpy(record.f2BC, cursor, 0x80);
        cursor += 0x80;
    }
    if (record.f1C & 0x200) {
        if (func_0011A2DC(&record, D_0016A080, 0x15) == 0) {
            libc_strncpy(record.f33C, (char *)D_0016A080 + 0x15, 0x80);
        } else {
            record.f18 = -0x3C6;
        }
    }
    record.f3BC = *cursor++;
    if (record.f3BC == 1) {
        if ((u32)record.f18 < 2) {
            D_00169D28 |= record.f1C;
        } else {
            D_00169D28 = D_21D990;
        }
    }
    if (D_1BCB14 != 0) {
        D_1BCB14(&record, D_1BC91C);
    }
    return cursor - message;
}
