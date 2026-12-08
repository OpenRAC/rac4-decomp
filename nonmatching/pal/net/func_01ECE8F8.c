/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 15/300 (7 words differ).
 *
 * The previous PAL draft reports BYTES 10/300 and 7/7 positional references in both PAL
 * carriers. This ABI-corrected draft replaces the incompatible memory-fill declaration.
 *
 * Best retained candidate nonmatching/pal/net/func_01ECE8F8.c, BYTES 10/300, prior 7/7
 * placements. Its memset declaration is obsolete. The best completed ABI-corrected candidate
 * p1.c gives BYTES 15/300. Using local notice field loads in p2 gives 20/300. Differences
 * involve v0/v1 for the control pointer and field reads/stores at +0xD4 through +0xF4. Any
 * future match needs the canonical fill declaration and a registrar whose callback type
 * accepts the four live arguments and returns a length/status word. The p3.c field assignment
 * permutation increased the difference to 43/300.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01ECE8F8__pal nonmatching/pal/net/func_01ECE8F8.c --diff
 */
/*
 * PAL near match. Stock verdict: BYTES 10/300 (4 words differ).
 * Positional PAL relocation audit: 7/7 references agree in both carriers.
 * The HI/LO temporary at +0xD0/+0xD4 and the group-word and peer-byte load order at
 * +0xDC/+0xE0 differ.
 * The callback path needs a valid session, message and initialized global control context. The
 * 01ECCEC8 registrar uses a legacy void declaration. The PAL handler consumes four arguments
 * and returns 6.
 * The ignored-result memset import retains a local legacy void/signed-size declaration. Use
 * the canonical address-return/unsigned-size type when reconciling imports.
 * From the clone root:
 * python tools/check_func.py --version pal func_01ECE8F8__pal nonmatching/pal/net/func_01ECE8F8.c --diff
 */
#include "net_transfer_record.h"

typedef struct { char _p0[0xC]; s32 fC; } Node;
typedef struct { u8 f0; u8 _p1; u16 f2; u8 f4; } Msg;
typedef struct {
    u32 controlGroup;
    u32 peer;
    u32 index;
    u32 kind;
    s32 context;
} NoticePayload;

typedef struct {
    char _p0[0x404];
    s32 f404;
    char _p408[0x70];
    void (*f478)(NoticePayload *);
    s32 f47C;
} Sess;

extern s32 func_01EC98E8(u32 arg0);
extern s32 func_01EC97D0(u32 id);
extern void func_01EC9BA0(s32 a, s32 id, u32 code);
extern void *func_0011A518(void *, s32, u32);

s32 func_01ECE8F8__pal(Sess *sess, s32 a1, s32 a2, Msg *msg) {
    Node *n;
    u8 v;
    NoticePayload notice;

    if (sess->f478 == NULL) {
        if (msg->f4 == 1) {
            v = msg->f0;
            n = (Node *)func_01EC98E8(msg->f2);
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
            n = (Node *)func_01EC98E8(msg->f2);
            if (n != NULL) {
                v = msg->f0;
                n->fC = v;
                if (v == sess->f404) {
                    func_01EC97D0(msg->f2);
                }
            }
        }
        func_0011A518(&notice, 0, sizeof(notice));
        notice.controlGroup = *(u32 *)(D_00167F38 + 0x138);
        notice.peer = msg->f0;
        notice.index = msg->f2;
        notice.kind = msg->f4;
        notice.context = sess->f47C;
        sess->f478(&notice);
    }
    return 6;
}
