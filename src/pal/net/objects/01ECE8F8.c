/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct { u8 f0; u8 _p1; u16 f2; u8 f4; } Msg;
typedef struct {
    char _p0[0x404];
    s32 f404;
    char _p408[0x70];
    void (*f478)(void *);
    void *f47C;
} Sess;

extern s32 func_01EC98E8(u32 arg0);
extern s32 func_01EC97D0(u32 id);
extern void func_01EC9BA0(s32 a, s32 id, u32 code);
extern void *libc_memset(void *, s32, s32);

s32 func_01ECE8F8__pal(Sess *sess, s32 a1, s32 a2, Msg *msg) {
    Ent *n;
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
            n = (Ent *)func_01EC98E8(msg->f2);
            if (n != NULL) {
                n->f0C = v;
                if (v == sess->f404) {
                    func_01EC97D0(msg->f2);
                }
                func_01EC9BA0(n->f0C, msg->f2, -2);
            }
        }
    } else {
        if (msg->f4 == 1) {
            n = (Ent *)func_01EC98E8(msg->f2);
            if (n != NULL) {
                v = msg->f0;
                n->f0C = v;
                if (v == sess->f404) {
                    func_01EC97D0(msg->f2);
                }
            }
        }
        libc_memset(&st, 0, 0x14);
        st.f138 = ((NetTransferRecordTable *)net_object_context)->f138;
        st.f0 = msg->f0;
        st.f2 = msg->f2;
        st.f4 = msg->f4;
        st.f47C = sess->f47C;
        sess->f478(&st);
    }
    return 6;
}
