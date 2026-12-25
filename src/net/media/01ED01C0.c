/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_map_transport_error(s32);
extern u16 *net_media_get_channel_talkers(void *, u8);
extern s32 net_transport_api[];

typedef struct Type1 {
    u8 pad0[0x14];
    u32 f14;
    u8 pad1[0x60];
    u8 f78;
    s32 f7C;
} Type1;

typedef struct Type3 {
    u8 pad0[0x14];
    s32 f14;
} Type3;

typedef struct Type2 {
    u8 pad0[0x474];
    s32 f474;
    u8 pad1[0x10];
    Type3 *f488;
} Type2;

typedef struct Type4 {
    u8 pad0[0x70];
    s32 (*f70)(s32, u8, u32 *);
} Type4;

extern Type1 *net_media_get_session(Type2 *arg0);

/* Sets `*result` to 1 when the current channel has at least two members and either the pending
   flag is set, a talker slot is free, or the members outnumber the slots by one; otherwise 0.
   Returns 0 or an error code. */
s32 func_01ED01C0(Type2 *conn, s32 *result) {
    u32 member_count;
    s32 has_free_slot;
    s32 r;
    Type1 *media;
    u16 *talkers;
    u16 *var_a0;
    u32 temp_a1;
    u32 var_a2;
    Type4 *obj;

    has_free_slot = 0;
    if (result == 0) {
        return 0x17;
    }
    media = net_media_get_session(conn);
    if (media == 0) {
        return 0x17;
    }
    talkers = net_media_get_channel_talkers(conn, media->f78);
    if (talkers != 0) {
        temp_a1 = media->f14;
        var_a2 = 0;
        if (temp_a1 != 0) {
            var_a0 = talkers;
            do {
                if (*var_a0 == 0xFFFE) {
                    has_free_slot = 1;
                }
                var_a0++;
                var_a2++;
            } while (var_a2 < temp_a1);
        }
    }
    obj = (Type4 *)net_transport_api[0];
    r = dme_map_transport_error(obj->f70(conn->f474, media->f78, &member_count));
    if (r != 0) {
        return r;
    }
    if (member_count < 2) {
        *result = 0;
    } else if (media->f7C != 0) {
        *result = 1;
    } else if (has_free_slot != 0) {
        *result = 1;
    } else if (conn->f488->f14 + 1 == member_count) {
        *result = 1;
    } else {
        *result = 0;
    }
    return 0;
}
