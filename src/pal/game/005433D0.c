/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x250 - 0x14];
    u8 active;
    u8 pad251[7];
    s32 mode;
    u8 pad25C[0x1606 - 0x25C];
    s16 limitA, limitB;
} Profile;

typedef struct {
    u8 pad0[4];
    void *record;
} State;

typedef struct {
    u8 pad0[0x2F28];
    State *state;
    u8 pad2F2C[0x34];
    f32 timerB, timerA;
    u8 pad2F68[0x288];
} Player;

typedef struct { u8 bytes[0xC0]; } Record;

extern s32 *hero_count_ptr;
extern Player local_heroes[];
extern Profile D_001721E0[];
extern s32 D_0021EED4;
extern u8 D_00171DBD[];
extern Record D_00212220[];
extern u8 *D_L00_0021E070;
extern u8 D_00212570[];
extern s32 func_00527668(void *);
extern Player *func_00511CC0(s32);
extern void copy_aligned(void *, const void *, s32);
extern void func_0015C760(s32);
extern void func_0015B380(void);
extern s32 dme_update(void);
extern u8 func_0015C770(void);

/* Update the two inactivity timers and preserve the player records across a mode change. */
void func_005433D0(void)
{
    Player *p = local_heroes;
    Player *player;
    s32 i;

    if (*hero_count_ptr <= 0)
        return;
    do {
        if (!func_00527668(p)) {
            p->timerA += 0.02f;
            p->timerB += 0.02f;
        } else {
            p->timerA -= 0.002f;
            p->timerB -= 0.018f;
            p->timerA = p->timerA > 0.0f ? p->timerA : 0.0f;
            p->timerB = p->timerB > 0.0f ? p->timerB : 0.0f;
        }
        if (p->timerA > D_001721E0[0].limitA || p->timerB > D_001721E0[0].limitB) {
            p->timerA = 0.0f;
            p->timerB = 0.0f;
            D_0021EED4 = 1;
            D_00171DBD[0] = 0;
            for (i = 0; i < *hero_count_ptr; i++) {
                player = func_00511CC0(i);
                if (player && player->state && player->state->record)
                    copy_aligned(&D_00212220[i], player->state->record, sizeof(Record));
            }
            copy_aligned(D_00212570, D_L00_0021E070, 0x1C4);
            D_L00_0021E070 = D_00212570;
            func_0015C760(D_001721E0[0].f10);
            func_0015B380();
            dme_update();
            func_0015C770();
            D_001721E0[0].active = D_001721E0[0].mode = 1;
            for (i = 0; i < *hero_count_ptr; i++) {
                player = func_00511CC0(i);
                if (player && player->state)
                    player->state->record = &D_00212220[i];
            }
        }
    } while (0);
}
