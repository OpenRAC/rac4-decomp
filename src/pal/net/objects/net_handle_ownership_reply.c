/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { u8 f0; u8 _p1; u16 f2; u8 f4; } Msg;
typedef struct {
    char _p0[0x404];
    s32 f404;
    char _p408[0x70];
    void (*f478)(void *);
    void *f47C;
} Sess;

extern s32 net_object_get(u32 arg0);
extern s32 net_object_link(u32 id);
extern void net_object_call_owner_handler(s32 a, s32 id, u32 code);
extern void *libc_memset(void *, s32, s32);

s32 net_handle_ownership_reply(Sess *sess, s32 a1, s32 a2, Msg *msg) {
    NetStreamRecord *n;
    u8 v;
    struct {
        void *f138;
        u32 f0;
        u32 f2;
        u32 f4;
        void *f47C;
    } st;

    if (sess->f478 == NULL) {
        if (msg->f4 == 1) {
            v = msg->f0;
            n = (NetStreamRecord *)net_object_get(msg->f2);
            if (n != NULL) {
                n->owner_client = v;
                if (v == sess->f404) {
                    net_object_link(msg->f2);
                }
                net_object_call_owner_handler(n->owner_client, msg->f2, -2);
            }
        }
    } else {
        if (msg->f4 == 1) {
            n = (NetStreamRecord *)net_object_get(msg->f2);
            if (n != NULL) {
                v = msg->f0;
                n->owner_client = v;
                if (v == sess->f404) {
                    net_object_link(msg->f2);
                }
            }
        }
        libc_memset(&st, 0, 0x14);
        st.f138 = ((NetTransferRecordTable *)net_object_context)->session;
        st.f0 = msg->f0;
        st.f2 = msg->f2;
        st.f4 = msg->f4;
        st.f47C = sess->f47C;
        sess->f478(&st);
    }
    return 6;
}
