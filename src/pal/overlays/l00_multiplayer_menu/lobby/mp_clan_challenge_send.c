#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Ctx {
    u8 pad0[0x3C];
    u8 *x3C;
} Ctx;

typedef struct Msg {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 padC[0xF];
    char text[0x185];
} Msg;

typedef struct Ids {
    s32 x0;
    u8 pad4[0x8];
    s32 xC;
} Ids;

typedef struct Node {
    s32 x0;
    u8 pad4[0x4];
    s32 x8;
    u8 padC[0x190];
    struct Node *x19C;
} Node;

extern Ids D_003F3D58;
s32 D_00220AF4 = -1;
s32 D_00220AF8 = -1;
extern u8 D_00220B0C;
extern Node *mp_message_queue_head;
extern char D_00220B18[];
extern char *libc_strcpy(char *, char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 mp_message_send(Msg *);
extern void mp_message_queue_remove(s32, s32);

// Sends a message for (a, b) through `mp_message_send` and remembers the pair
// in D_00220AF4/D_00220AF8 (both reset to -1 if sending fails). If the flag
// D_00220B0C is set, finds the matching node in the list at `mp_message_queue_head`, sends
// a second message for it, calls `mp_message_queue_remove` and clears the flag.
s32 mp_clan_challenge_send(s32 a, s32 b)
{
    Msg m;
    Msg m2;
    Node *n;
    s32 r;

    m.x0 = D_003F3D58.x0;
    m.x4 = 1;
    m.x8 = b;
    libc_strcpy(m.text, (char *)((Ctx *)mp_session_pal)->x3C + 4);
    D_00220AF4 = a;
    D_00220AF8 = b;
    r = mp_message_send(&m);
    if (r == 0) {
        D_00220AF4 = -1;
        D_00220AF8 = -1;
    } else if (D_00220B0C != 0) {
        for (n = mp_message_queue_head; n != 0; n = n->x19C) {
            if (n->x0 == D_003F3D58.x0) {
                m2.x8 = n->x8;
                m2.x0 = D_003F3D58.xC;
                m2.x4 = 1;
                libc_sprintf(m2.text, D_00220B18, 0x33E2, (char *)((Ctx *)mp_session_pal)->x3C + 4);
                mp_message_send(&m2);
                mp_message_queue_remove(D_003F3D58.x0, n->x8);
                D_00220B0C = 0;
                break;
            }
        }
    }
    return r;
}
