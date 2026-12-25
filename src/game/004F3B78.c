/* cflags: -O2 -G8 -Wuninitialized */
/* PAL donor: src/pal/game/004F4BE0.c at 361872b7d6544fdf22c29ffb2dbf0175e834c990. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
/* Unknown record spans preserve the observed field offsets. */
typedef struct {
    unsigned char f00[0x18];
    short f18;
    unsigned char f1a[0x1aa];
    int f1c4;
    int f1c8;
    int f1cc;
    int f1d0[5];
    int f1e4;
} Type1;
typedef struct {
    unsigned char f00[7];
    unsigned char f07;
} Type2;
typedef struct {
    int f00[0x24];
    int f90[132];
} Type3;
typedef struct {
    int f00[4];
    unsigned int f10;
} Type4;
extern Type1 memcard_state[];
extern Type2 D_00206948[];
extern Type3 D_001D2200[];
extern Type4 D_00239740[];
extern unsigned char occlusion_mask[];
extern int is_online_game, game_state, D_0022130C, D_002212E0, current_level;
void fill_words(void *, int, int);
void func_0047F568(int, int, int, int, int);
void func_0047EFA8(void);
void anim_layer_pool_clear(void);
void func_00126E20(int);
void snd_queue_command_50(int, int, int, int, int);
void func_00159128(void);
int func_00157F98(void);
void sound_voices_reset(void);
void func_00489368(void);
void func_00158598(int);
void func_00158568(void);
void memcard_update(void);
void func_00464B60(void);
void func_00465DF8(int);
int func_00489C28(int);
void func_00161CF0(void);
void func_0015ADA8(void);
void func_004494E8(int, int);
void func_004635C8(void);
void func_001634A8(int);
void func_004E80F8(void);
/* Drains pending resources and waits for active operations before teardown. */
void func_004F3B78(void) {
    int i;
    fill_words(occlusion_mask, -1, 128);
    if (is_online_game == 1) {
        func_0047F568(6, 2, 0, 0, 0);
        func_0047EFA8();
    } else
        game_state = 6;
    D_00239740[0].f10 |= 0x80000000;
    if (is_online_game == 0)
        anim_layer_pool_clear();
    func_00126E20(0);
    snd_queue_command_50(2, 0, 0, 0, 0);
    func_00159128();
    func_00157F98();
    sound_voices_reset();
    func_00489368();
    D_00206948[0].f07 = 1;
    for (i = 0; i < 132; i++) {
        if (D_001D2200[0].f90[i]) {
            func_00158598(D_001D2200[0].f90[i]);
            func_00158568();
            D_0022130C = 0;
            D_001D2200[0].f90[i] = 0;
        }
    }
    while (memcard_state[0].f1c4 >= 3 || memcard_state[0].f1cc >= 0) {
        memcard_update();
        func_00464B60();
    }
    if (memcard_state[0].f1e4)
        memcard_state[0].f1e4 = 0;
    if (memcard_state[0].f18 >= 0)
        memcard_state[0].f18 = -1;
    func_00465DF8(0);
    D_00206948[0].f07 = 0;
    func_00489C28(1);
    while (func_00157F98()) {
        if (is_online_game == 1) {
            func_00161CF0();
            func_0015ADA8();
        }
    }
    D_00206948[0].f07 = 1;
    func_004494E8(6, 0);
    current_level = D_002212E0;
    func_004635C8();
    func_001634A8(1);
    D_00206948[0].f07 = 0;
    func_004E80F8();
}
