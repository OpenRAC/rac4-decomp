#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"

typedef struct Text2 {
    char c[2];
} Text2;

typedef struct Msg {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 padC[0xF];
    char text[0x185];
    s32 value;
} Msg;

typedef struct Profile {
    u8 pad0[0xC];
    s32 xC;
    u8 pad10[0x4];
    s32 x14;
} Profile;

extern Profile D_001721E0;
extern s32 D_003F41D8[];
s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_id = -1;
extern char D_00220C80[];
extern char D_00220C90[];
extern void dme_my_index(s32 *, s32);
extern s32 func_001614B8(void);
extern s32 libc_sprintf(char *, const char *, ...);
extern void func_L00_0070D8B0(Msg *);

// Builds a message for id and passes it to func_L00_0070D8B0: with full set,
// its text is formatted from D_00220C80 with two mode letters and two values;
// otherwise it is the two-byte text at D_00220C90.
void mp_lobby_send_state_reply(s32 id, s32 full)
{
    Msg m;

    m.x0 = D_003F41D8[0];
    m.x4 = 1;
    m.x8 = id;
    if (full) {
        m.value = -1;
        if (mp_lobby_destination_kind == 1) {
            dme_my_index(&m.value, D_001721E0.xC);
        }
        libc_sprintf(m.text, D_00220C80, func_001614B8() ? 0x2B : 0x2D,
                      D_001721E0.x14 == 1 ? 0x31 : 0x32, mp_lobby_id, m.value);
    } else {
        *(Text2 *)m.text = *(Text2 *)D_00220C90;
    }
    func_L00_0070D8B0(&m);
}
