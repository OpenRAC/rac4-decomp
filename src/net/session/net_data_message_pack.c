/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_write_le16(u8 *arg0, s32 arg1);

/* Packs a message of type 4, 5, 6, 0xB to 0xE: type, a length byte whose top bit marks an added
   halfword extra_id, then arg5 bytes from data, and for type 0xB a list of halfwords from list.
   Copies it to arg0 and stores its length in *out_length; returns 2 on bad input. */
s32 net_data_message_pack(void *out, u32 capacity, s32 *out_length, s32 arg3, s32 extra_id, s32 arg5, void *data, void *list, u32 list_count) {
    u8 buf[0x200];
    s32 *sp200 = out_length;
    u8 *cursor = buf;
    u8 *temp_a0;
    s32 length;
    s32 type = arg3 & 0xFF;
    s32 data_len = arg5 & 0xFF;
    s32 temp_a2;
    s32 temp_a3;
    s32 flag;

    if ((u32)((type + 0xF5) & 0xFF) >= 2 && type != 0xE && type != 0xD && type != 4 && type != 5 && type != 6) {
        return 2;
    }
    {
        *cursor = (u8)type;
        cursor += 1;
        flag = data_len;
        if (extra_id != 0) {
            flag = data_len | 0x80;
        }
        *cursor = (u8)flag;
        cursor += 1;
        length = 2;
        if (extra_id != 0) {
            temp_a0 = cursor;
            cursor += 2;
            length = 4;
            dme_write_le16(temp_a0, extra_id & 0xFFFF);
        }
        temp_a0 = cursor;
        cursor += data_len;
        libc_memcpy(temp_a0, data, data_len);
        length += data_len;
        if (type == 0xB) {
            if (list == NULL) {
                return 2;
            }
            if (list_count == 0) {
                return 2;
            }
            if (list_count >= 2) {
                temp_a0 = cursor;
                cursor += 2;
                length += 2;
                dme_write_le16(temp_a0, list_count & 0xFFFF);
            }
            temp_a2 = list_count * 2;
            temp_a3 = length + temp_a2;
            if ((u32)temp_a3 >= capacity) {
                return 2;
            }
            length = temp_a3;
            libc_memcpy(cursor, list, temp_a2);
        }
        if (capacity < (u32)length || out == NULL) {
            return 2;
        }
        libc_memcpy(out, buf, length);
        *sp200 = length;
        return 0;
    }
}
