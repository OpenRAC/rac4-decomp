#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void online_session_create(void);
extern s32 func_01EC9730(s32 arg0, s32 arg1);

struct S {
    u8 pad0[0x8];
    s32 f8;
    u8 padC[0x4];
    s32 f10;
    u8 pad14[0x218 - 0x14];
    s32 f218;
    u8 pad21C[0x4];
    s32 f220;
    u8 pad224[0x250 - 0x224];
    u8 f250;
    u8 pad251[0x3];
    s32 f254;
    s32 f258;
};
extern struct S online_session_state;
extern s32 D_002120F4[];
extern void (*D_0021DB94[1])(void);

/* Syncs the state block's counter at 0x254 with 0x10, then runs the optional callback. */
void func_0015B498(void) {
    struct S *p = &online_session_state;
    s32 count = p->f10;

    D_002120F4[0] = count;
    if (p->f258 == 1) {
        p->f250 = 1;
        p->f254 = count;
        online_session_create();
    } else {
        p->f250 = 0;
        func_01EC9730((s32)&p->f254, p->f8);
        if (p->f10 == p->f254) {
            p->f250 = 1;
            online_session_create();
        }
    }
    online_session_state.f220 = online_session_state.f218;
    if (D_0021DB94[0] != 0) {
        D_0021DB94[0]();
    }
}
