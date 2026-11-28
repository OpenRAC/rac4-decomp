/* Not matching yet: BYTES 10/300 (tools/try_func.py func_01ECE8F8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x138];
    s32 f138;
};

typedef struct { char _p0[0xC]; s32 fC; } Node;
typedef struct { u8 f0; u8 _p1; u16 f2; u8 f4; } Msg;
typedef struct {
    char _p0[0x404];
    s32 f404;
    char _p408[0x70];
    void (*f478)(void *);
    s32 f47C;
} Sess;

extern Type1 *D_00167F38;
extern Node *func_01EC98E8(u32 arg0);
extern void func_01EC97D0(u32 id);
extern void func_01EC9BA0(s32 a, s32 id, s32 code);
extern void func_0011A518(void *, s32, s32);

s32 func_01ECE8F8(Sess *sess, s32 a1, s32 a2, Msg *msg) {
    Node *n;
    u8 v;
    u32 st[5];

    if (sess->f478 == NULL) {
        if (msg->f4 == 1) {
            v = msg->f0;
            n = func_01EC98E8(msg->f2);
            if (n != NULL) {
                n->fC = v;
                if (v == sess->f404) {
                    func_01EC97D0(msg->f2);
                }
                func_01EC9BA0(n->fC, msg->f2, -2);
            }
        }
    } else {
        if (msg->f4 == 1) {
            n = func_01EC98E8(msg->f2);
            if (n != NULL) {
                v = msg->f0;
                n->fC = v;
                if (v == sess->f404) {
                    func_01EC97D0(msg->f2);
                }
            }
        }
        func_0011A518(st, 0, 0x14);
        st[0] = D_00167F38->f138;
        st[1] = msg->f0;
        st[2] = msg->f2;
        st[3] = msg->f4;
        st[4] = sess->f47C;
        sess->f478(st);
    }
    return 6;
}
