/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s8 f10;
    void *f14;
    s32 f18[2];
} Req;

typedef struct {
    u8 pad0[0x14];
    u32 f14;
    u8 pad18[0x40 - 0x18];
    void (*f40)(Req *);
    void *f44;
    u8 pad48[0x78 - 0x48];
    u8 f78;
    u8 pad79[3];
    s32 f7C;
    u8 pad80[0x14];
    s32 f94;
} Room;

typedef struct {
    u8 pad0[0x474];
    s32 f474;
} Sess;

typedef struct {
    u8 pad0[0x14];
    s32 (*f14)(s32, u16 *);
    u8 pad18[0x70 - 0x18];
    s32 (*f70)(s32, u8, u32 *);
    s32 (*f74)(s32, u8, u16, u32 *);
} Ops;

extern Ops *net_transport_api[];
extern Room *net_media_get_session(Sess *);
extern s32 dme_map_transport_error(s32);
extern u16 *net_media_get_channel_talkers(Sess *, u8);
extern s32 func_01ED0678(Sess *);
extern s32 func_01ED09B0(Sess *, Req *);

/* When the channel has someone to talk to and a talker slot allows it, takes a frame from the
   audio capture callback and sends it. Returns 0 or an error code. */
s32 func_01ED0488(Sess *session) {
    Req frame;
    u16 local_id;
    u32 is_member;
    u32 member_count;
    s32 has_free_slot;
    s32 flag;
    Room *media;
    s32 error;
    s32 r0;
    s32 r1;
    s32 r2;
    u16 *talkers;
    u32 i;
    has_free_slot = 0;
    member_count = 0;
    is_member = 0;
    media = net_media_get_session(session);
    if (media == 0) {
        return 0x17;
    }
    r0 = dme_map_transport_error(net_transport_api[0]->f14(session->f474, &local_id));
    if (r0 != 0) {
        return r0;
    }
    if (local_id == 0xFFFE) {
        return 0;
    }
    r1 = dme_map_transport_error(net_transport_api[0]->f74(session->f474, media->f78, local_id, &is_member));
    if (r1 != 0) {
        return r1;
    }
    if (is_member == 0) {
        return 0;
    }
    r2 = dme_map_transport_error(net_transport_api[0]->f70(session->f474, media->f78, &member_count));
    if (r2 != 0) {
        return r2;
    }
    if (member_count < 2) {
        return 0;
    }
    if (media->f7C == 0) {
        talkers = net_media_get_channel_talkers(session, media->f78);
        if (talkers != 0) {
            for (i = 0; i < media->f14; i++) {
                if (talkers[i] == 0xFFFE) {
                    has_free_slot = 1;
                }
            }
        }
    }
    if (media->f7C != 0 || has_free_slot || media->f14 + 1 == member_count) {
        frame.f4 = media->f94;
        frame.f10 = 0;
        frame.f8 = 0x800;
        frame.f14 = media->f44;
        frame.f0 = 0;
        frame.fC = 0;
        if (media->f40 != 0) {
            media->f40(&frame);
        }
        if (frame.fC != 0) {
            flag = media->f7C;
            frame.f4 = media->f94;
            if (flag == 0) {
                error = func_01ED0678(session);
                if (error != 0) {
                    return error;
                }
            }
            error = func_01ED09B0(session, &frame);
            if (error != 0) {
                return error;
            }
        }
    }
    return 0;
}
