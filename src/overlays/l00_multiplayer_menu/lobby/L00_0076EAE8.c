#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

extern void libc_strcpy(void *, void *);
extern s32 func_0015A170(void *);
extern s32 func_0015AA58(void);
extern void func_00161118(s32 val);
extern u8 func_00161320(void);
extern void func_00161A98(s32 arg0);
extern void func_00162760(s32);
extern s32 func_L00_0076E678(void *, s32, s32, s32);
extern s32 func_L00_0076E838(void *, s32, s32);
extern s32 func_L00_0076EA40(void *);
extern void func_L00_0076F280(void *);
extern s32 func_L00_0076F770(void *);
extern s32 func_L00_0076FF18(void *);
extern void func_L00_0077CC50(s32);
extern void *mp_session;
extern u8 D_172160[];
extern u8 D_17233C[];

/* Joins the multiplayer game: drains the pending game queries, runs the join steps, connects,
   and leaves the game again if any step fails. Returns nonzero on success. */
s32 func_L00_0076EAE8(u8 *game, s32 world_id, s32 password, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 ok;
    u8 *s4p;

    if (func_L00_0076FF18(game) == 0) {
        return 0;
    }
    s4p = D_172160;
    func_L00_0077CC50(*(s32 *)((u8 *)mp_session + 0x68));
    game[3] = 0;
    game[0x11] = 0;
    *(s32 *)(s4p + 0x124) = world_id;
    ok = func_L00_0076E678(game, world_id, password, arg4);
    if (ok != 0) {
        ok = (func_0015A170(game + 0x48) != 0) ? 0 : ok;
        if (ok != 0) {
            *(s32 *)(s4p + 0x2C) = arg3;
            ok = (func_0015AA58() != 0) ? 0 : ok;
        }
    }
    if (func_00161320() != 0) {
        if (ok == 0) {
            func_L00_0076F280(game);
        }
        return ok;
    }
    if (ok != 0) {
        func_00161118(world_id);
        ok = func_L00_0076E838(game, arg5, arg6);
        if (ok != 0) {
            ok = func_L00_0076EA40(game);
            if (ok != 0 && game[0x12] == 0) {
                ok = func_L00_0076F770(game);
            }
        }
    }
    if (password != 0) {
        libc_strcpy(D_17233C, (void *)password);
    } else {
        D_172160[0x1DC] = 0;
    }
    if (ok == 0) {
        func_L00_0076F280(game);
    } else {
        func_00161A98(6);
        func_00162760(1);
    }
    return ok;
}
