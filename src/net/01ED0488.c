/* cflags: @ee296 -O2 -G0 */
#include "common.h"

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

extern Ops *D_00167F3C[];
extern Room *func_01ED2458(Sess *);
extern s32 func_01EA42D8(s32);
extern u16 *func_01ED0BE0(Sess *, u8);
extern s32 func_01ED0678(Sess *);
extern s32 func_01ED09B0(Sess *, Req *);

// Checks the room's channel state through the callback table and, when it is ready, reports it to the room callback.
s32 func_01ED0488(Sess *session) {
    Req req;
    u16 id;
    u32 a;
    u32 b;
    s32 found;
    s32 flag;
    Room *room;
    s32 r;
    s32 r0;
    s32 r1;
    s32 r2;
    u16 *p;
    u32 i;
    found = 0;
    b = 0;
    a = 0;
    room = func_01ED2458(session);
    if (room == 0) {
        return 0x17;
    }
    r0 = func_01EA42D8(D_00167F3C[0]->f14(session->f474, &id));
    if (r0 != 0) {
        return r0;
    }
    if (id == 0xFFFE) {
        return 0;
    }
    r1 = func_01EA42D8(D_00167F3C[0]->f74(session->f474, room->f78, id, &a));
    if (r1 != 0) {
        return r1;
    }
    if (a == 0) {
        return 0;
    }
    r2 = func_01EA42D8(D_00167F3C[0]->f70(session->f474, room->f78, &b));
    if (r2 != 0) {
        return r2;
    }
    if (b < 2) {
        return 0;
    }
    if (room->f7C == 0) {
        p = func_01ED0BE0(session, room->f78);
        if (p != 0) {
            for (i = 0; i < room->f14; i++) {
                if (p[i] == 0xFFFE) {
                    found = 1;
                }
            }
        }
    }
    if (room->f7C != 0 || found || room->f14 + 1 == b) {
        req.f4 = room->f94;
        req.f10 = 0;
        req.f8 = 0x800;
        req.f14 = room->f44;
        req.f0 = 0;
        req.fC = 0;
        if (room->f40 != 0) {
            room->f40(&req);
        }
        if (req.fC != 0) {
            flag = room->f7C;
            req.f4 = room->f94;
            if (flag == 0) {
                r = func_01ED0678(session);
                if (r != 0) {
                    return r;
                }
            }
            r = func_01ED09B0(session, &req);
            if (r != 0) {
                return r;
            }
        }
    }
    return 0;
}
