#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

extern s32 D_003F3D68[];
s32 mp_clan_challenge_game = 0x73;
s32 mp_clan_challenge_target = -1;
extern s32 libc_strcpy(void *, void *);
extern void func_L00_00709AC8(void *);
extern void func_L00_0070A830(void);

typedef struct {
    s8 pad[0x3C];
    s8 *f3C;
} Glob;
extern Glob *mp_session;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s8 pad[0xF];
    s8 name[0x1A0 - 0x1B];
} State;

/* Cancels the outgoing clan challenge: sends the cancel message to its target and clears the
   pending state. */
void func_L00_0070A7A8(void) {
    State request;
    s32 none;

    request.f0 = D_003F3D68[0];
    request.f4 = 1;
    request.f8 = mp_clan_challenge_target;
    libc_strcpy(request.name, mp_session->f3C + 4);
    none = -1;
    mp_clan_challenge_target = none;
    mp_clan_challenge_game = none;
    func_L00_0070A830();
    func_L00_00709AC8(&request);
}
