#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
} Lobby;

typedef struct {
    void (*f0)(void);
    u32 f4;
    void (*f8)(void);
    u32 fC;
    void (*f10)(void);
    u32 f14;
    void (*f18)(void);
    u32 f1C;
    void (*f20)(void);
    u32 f24;
    u32 f28;
} NetCallbacks;

typedef struct {
    u8 pad0[0x2D4];
    u8 online;
    u8 pad2D5;
    u8 f2D6;
    u8 pad2D7;
    s32 f2D8;
} Type3;

extern void *libc_memset(void *, s32, s32);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void func_0015D818(void);
extern void func_0015D650(void);
extern void func_0015D678(void);
extern void func_0015D6A0(void);
extern void func_0015D6C8(void);
extern void func_00161118(s32 val);
extern s32 func_00161238(s32 a0);
extern s32 func_1ED5B90(NetCallbacks *, s32 *);
extern Type3 D_172160[];

/* Starts the network lobby: registers the callbacks, and on success marks the lobby online and
   clears the world id. Returns 0 and records error 5 on failure. */
/* Register callbacks and update the menu state according to the result. */
s32 func_L00_007749C8(Lobby *lobby) {
    NetCallbacks callbacks;
    s32 sp30;
    Type3 *profile;

    func_0015D818();
    libc_memset(&callbacks, 0, sizeof(callbacks));
    callbacks.f0 = func_0015D678;
    callbacks.f8 = func_0015D650;
    callbacks.f10 = 0;
    callbacks.f18 = func_0015D6A0;
    callbacks.f20 = func_0015D6C8;
    net_set_last_result(func_1ED5B90(&callbacks, &sp30));
    if (net_get_last_result() != 0) {
        lobby->error = 5;
        if (lobby->first_error == 0) {
            lobby->first_error = 5;
        }
        return 0;
    }

    profile = D_172160;
    profile->online = 1;
    profile->f2D8 = 0;
    profile->f2D6 = 0;
    func_00161238(1);
    func_00161118(-1);
    return 1;
}
