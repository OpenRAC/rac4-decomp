/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u32 first;
    u32 second;
    u32 third;
} Values;

typedef struct {
    u32 id;
    u8 pad04[0x9C];
    void *user;
    u8 padA4[0x18];
    void (*notify)(void *, u32, Values *, u32);
} Session;

extern char str_rt_msg_client_process_peer_query[];
extern s32 dme_read_le16(u8 *, u16 *);
extern s32 dme_read_le32(u8 *, u32 *);
extern s32 libc_printf(const char *, ...);
extern s32 net_session_is_index_valid(u32);

/* Read one setting, its kind and its number: a word is only read over, three halfwords go to the session's listener. */
s32 net_session_handle_peer_query(Session *session, s32 type, u8 *data, u32 size) {
    u16 number;
    u16 first;
    u16 second;
    u16 third;
    Values values;
    u32 word;
    u8 *cursor = data + 1;
    u32 kind;

    kind = *data;
    dme_read_le16(cursor, &number);
    cursor += 2;
    switch (kind) {
    case 0:
        dme_read_le32(cursor, &word);
        break;
    case 1:
        dme_read_le16(cursor, &first);
        cursor += 2;
        dme_read_le16(cursor, &second);
        cursor += 2;
        dme_read_le16(cursor, &third);
        if (session->notify != NULL) {
            u32 id = session->id;

            values.first = first;
            values.second = second;
            values.third = third;
            session->notify(session->user, number, &values, 1);
            if (net_session_is_index_valid(id) == 0) {
                return 0xCB23;
            }
        }
        break;
    default:
        libc_printf(str_rt_msg_client_process_peer_query, kind);
        return 2;
    }
    return 0;
}
