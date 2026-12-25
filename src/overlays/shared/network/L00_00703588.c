#include "common.h"
#include "names/game.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x250 - 0x14];
    u8 x250;
    u8 pad251[0x258 - 0x251];
    s32 x258;
} Profile;

typedef struct {
    s32 x0;
    void *x4;
} Link;

typedef struct {
    u8 pad0[0x2F28];
    Link *x2F28;
} Player;

typedef struct {
    u8 b[0xC0];
} Rec;

extern Profile online_session_state;
extern s32 *hero_count_ptr;
extern u8 *match_setup;
extern s32 D_0021E734;
extern u8 D_00171D38[];
extern Rec D_002121A0[];
extern u8 D_002124F0[];

extern void copy_aligned(void *, const void *, s32);
extern Player *local_hero_get(s32);
extern void func_0015C750(s32);
extern void func_0015B370(void);
extern void dme_update(void);
extern void func_0015C760(void);

/* If the message names the local client (`online_session_state` +0x10), copies each player record and the
   session settings into local buffers, runs a short sequence of network calls and points the
   players at the copies. Returns 1. Probably a host change. */
s32 func_L00_00703588(s32 a0, s32 a1, s32 a2, void *message) {
    u8 buf[16];
    u8 t;
    s32 client_index;
    s32 i;
    s32 j;
    Player *p;
    Link *l;

    copy_aligned(buf, message, 1);
    t = buf[0];
    if (t == 0xFF) {
        client_index = -1;
    } else {
        client_index = t & 0xF;
    }
    if (client_index == online_session_state.f10) {
        D_0021E734 = 1;
        D_00171D38[5] = 0;
        for (j = 0; j < *hero_count_ptr; j++) {
            p = local_hero_get(j);
            if (p != 0 && (l = p->x2F28) != 0 && l->x4 != 0) {
                copy_aligned(&D_002121A0[j], l->x4, 0xC0);
            }
        }
        copy_aligned(D_002124F0, match_setup, 0x1C4);
        match_setup = D_002124F0;
        func_0015C750(online_session_state.f10);
        func_0015B370();
        dme_update();
        func_0015C760();
        online_session_state.x250 = online_session_state.x258 = 1;
        for (i = 0; i < *hero_count_ptr; i++) {
            p = local_hero_get(i);
            if (p != 0 && (l = p->x2F28) != 0) {
                l->x4 = &D_002121A0[i];
            }
        }
    }
    return 1;
}
