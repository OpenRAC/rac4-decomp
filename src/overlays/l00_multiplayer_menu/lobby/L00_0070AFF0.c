#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_L00_00709AC8();
extern char D_004B7030[];
extern s32 D_003F3D5C[];

typedef struct {
    s8 pad[0x3C];
    s32 *f3C;
} Glob;
extern Glob *mp_session;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type1;

s32 D_00220A4C = 0;
s32 D_00220A50 = 0;
s32 D_00220A54 = 0;
s32 D_00220A58 = 0;
u8 D_00220A60 = 0;

/* Accepts the pending incoming clan challenge by sending the challenger two ids of the game, our
   id and name, and remembers them. */
void func_L00_0070AFF0(s32 world_id, s32 game_id) {
    Type1 request;
    s32 *q;
    s32 v;
    s32 none = -1;
    s32 flag = D_00220A4C;
    s32 val = D_003F3D5C[0];
    s32 one = 1;

    request.f8 = flag;
    request.f0 = val;
    request.f4 = one;
    q = mp_session->f3C;
    v = *q;
    libc_sprintf(request.f1B, D_004B7030, world_id, game_id, v, q + 1);
    func_L00_00709AC8(&request);
    D_00220A4C = none;
    D_00220A50 = v;
    D_00220A58 = world_id;
    D_00220A54 = game_id;
    D_00220A60 = 0;
}
