/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_memcmp();
extern void libc_memset(void *, s32, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 net_lobby_received_field_flags;
extern u8 net_msg_4_1e_saved_text[];
extern s32 net_msg_4_11_context;
extern void (*net_msg_4_11_callback)(void *, s32);
extern s32 net_lobby_awaited_field_flags_short;

typedef struct {
    u8 request_id[0x15];
    u8 pad15[3];
    s32 status;
    s32 field_flags;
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
    s8 is_last;
} FieldReplyRecord;

/* Handler for message 0x11 of class 4: unpacks a record whose optional fields are selected by
   its flags word, merges the flags into the status word on the last message and passes the
   record to the application's callback. Returns the bytes read. */
s32 net_handle_msg_4_11(s32 x0, s32 x1, s32 x2, u8 *message)
{
    FieldReplyRecord record;
    u8 *cursor;

    libc_memset(&record, 0, 0x3C0);
    cursor = message;
    __builtin_memcpy(record.request_id, cursor, 0x15);
    cursor += 0x15;
    __builtin_memcpy(&record.status, cursor, 4);
    cursor += 4;
    __builtin_memcpy(&record.field_flags, cursor, 4);
    cursor += 4;
    if (record.field_flags & 4) {
        __builtin_memcpy(record.f20, cursor, 4);
        cursor += 4;
    }
    if (record.field_flags & 8) {
        __builtin_memcpy(record.f24, cursor, 0x80);
        cursor += 0x80;
    }
    if (record.field_flags & 0x10) {
        __builtin_memcpy(record.fA4, cursor, 0x80);
        cursor += 0x80;
        __builtin_memcpy(record.f124, cursor, 4);
        cursor += 4;
    }
    if (record.field_flags & 0x20) {
        __builtin_memcpy(record.f128, cursor, 0x100);
        cursor += 0x100;
    }
    if (record.field_flags & 0x40) {
        __builtin_memcpy(record.f228, cursor, 4);
        cursor += 4;
        __builtin_memcpy(record.f22C, cursor, 4);
        cursor += 4;
        __builtin_memcpy(record.f230, cursor, 4);
        cursor += 4;
    }
    if (record.field_flags & 0x80) {
        __builtin_memcpy(record.f234, cursor, 8);
        cursor += 8;
        __builtin_memcpy(record.f23C, cursor, 0x80);
        cursor += 0x80;
    }
    if (record.field_flags & 0x100) {
        __builtin_memcpy(record.f2BC, cursor, 0x80);
        cursor += 0x80;
    }
    if (record.field_flags & 0x200) {
        if (libc_memcmp(&record, net_msg_4_1e_saved_text, 0x15) == 0) {
            libc_strncpy(record.f33C, (char *)net_msg_4_1e_saved_text + 0x15, 0x80);
        } else {
            record.status = -0x3C6;
        }
    }
    record.is_last = *cursor++;
    if (record.is_last == 1) {
        if ((u32)record.status < 2) {
            net_lobby_received_field_flags |= record.field_flags;
        } else {
            net_lobby_received_field_flags = net_lobby_awaited_field_flags_short;
        }
    }
    if (net_msg_4_11_callback != 0) {
        net_msg_4_11_callback(&record, net_msg_4_11_context);
    }
    return cursor - message;
}
