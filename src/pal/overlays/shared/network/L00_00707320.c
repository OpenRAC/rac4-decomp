#include "common.h"
#include "names/pal/game.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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

extern Profile D_001721E0;
extern s32 *hero_count_ptr;
extern u8 *D_L00_0021E070;
extern s32 D_0021E7B4;
extern u8 D_00171DB8[];
extern Rec D_00212220[];
extern u8 D_00212570[];

extern void copy_aligned(void *, const void *, s32);
extern Player *func_00511CC0(s32);
extern void func_0015C760(s32);
extern void func_0015B380(void);
extern void dme_update(void);
extern void func_0015C770(void);

/* If the message names the local client (D_001721E0 +0x10), copies each player record and the
   session settings into local buffers, runs a short sequence of network calls and points the
   players at the copies. Returns 1. Probably a host change. */
s32 func_L00_00707320(s32 a0, s32 a1, s32 a2, void *message) {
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
    if (client_index == D_001721E0.f10) {
        D_0021E7B4 = 1;
        D_00171DB8[5] = 0;
        for (j = 0; j < *hero_count_ptr; j++) {
            p = func_00511CC0(j);
            if (p != 0 && (l = p->x2F28) != 0 && l->x4 != 0) {
                copy_aligned(&D_00212220[j], l->x4, 0xC0);
            }
        }
        copy_aligned(D_00212570, D_L00_0021E070, 0x1C4);
        D_L00_0021E070 = D_00212570;
        func_0015C760(D_001721E0.f10);
        func_0015B380();
        dme_update();
        func_0015C770();
        D_001721E0.x250 = D_001721E0.x258 = 1;
        for (i = 0; i < *hero_count_ptr; i++) {
            p = func_00511CC0(i);
            if (p != 0 && (l = p->x2F28) != 0) {
                l->x4 = &D_00212220[i];
            }
        }
    }
    return 1;
}
