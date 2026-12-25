#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xDF];
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0xF];
    u8 f17;
    u8 f18;
    u8 f19;
    u8 f1A;
    u8 pad1B;
    s32 f1C;
    s32 f20;
} Loader;

typedef struct {
    u8 pad0[0x5C];
    u8 *f5C;
    s32 f60;
    u8 pad64[0x10];
    s32 f74;
    s32 f78;
} LevelData;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} Counters;

extern Loader level_asset_load;
extern LevelData D_0023FF00;
extern Counters collision_hit;
extern Moby *moby_array;
extern Moby *moby_pool_end;
extern Moby *D_00222470;
extern Moby *D_0021EA8C;
extern s32 D_0021EA88;
extern u8 D_0024DCE0[];
extern u8 D_00269CE0[];
extern u8 D_004C8F48[];
extern s32 moby_group_lists[];
extern void func_L00_005D5E70(void);
extern void func_L00_005D5CE0(void *);
extern void moby_delete(void *);
extern void anim_layer_pool_clear(void);
extern void func_0046F6F8(void);
extern void func_00453630(void *, s32);
extern void level_mobys_spawn(void *, s32 *, s32);
extern void moby_pvars_load(void *, void *, s32 *, s32, Moby *);
extern void func_L00_005D3318(void *, void *, s32 *);
extern void pvar_relocate_pointers(void *, void *);
extern void func_L00_005D33D8(void *, s32 *, s32 *);
extern void func_L00_005D3540(void *, void *, s32 *);

/* Restarts the level's objects: clears the pending load, drops the mobys that do not persist, and builds the level's tables again. */
void func_L00_006965E0(s32 clear) {
    u8 *data = D_0023FF00.f5C;
    s32 sp0;
    s32 sp4;
    u8 *first;
    u8 *second;
    Moby *moby;
    s32 swap;
    Loader *load;
    s32 i;

    sp4 = 0;
    sp0 = 0;
    first = data + *(s32 *)(data + 0x14);
    second = data + *(s32 *)(data + 0x18);
    if (level_asset_load.f0 >= 0 && level_asset_load.f18 != 0) {
        func_L00_005D5E70();
    }
    load = &level_asset_load;
    swap = load->f20;
    load->f20 = load->f1C;
    load->f17 = 0;
    load->f1C = swap;
    if (load->f1A != 0) {
        load->f1A = 0;
        load->f18 = 1;
        func_L00_005D5CE0((void *)load->f1C);
    }
    if (clear != 0) {
        for (moby = moby_array; moby < D_0021EA8C; moby++) {
            if (!(moby->state & 0x80)) {
                moby_delete(moby);
            }
        }
        for (moby = moby_pool_end; moby->state != 0xFF; moby++) {
            if (!(moby->state & 0x80)) {
                moby_delete(moby);
            }
        }
        anim_layer_pool_clear();
        func_0046F6F8();
        collision_hit.f10 = 0;
        collision_hit.f14 = 0;
        func_00453630(D_0024DCE0, 0x1C000);
        func_00453630(D_00269CE0, 0xC0);
    }
    level_asset_load.f17 = 0;
    if (level_asset_load.f19 != 0) {
        level_asset_load.f19 = 0;
        level_asset_load.f17 = 1;
        level_mobys_spawn(data + *(s32 *)(data + 4), &sp0, 1);
    }
    D_0021EA8C = (Moby *)(D_0021EA88 + (*(s32 *)(data + *(s32 *)(data + 4)) << 8));
    func_00453630(D_0021EA8C, (u8 *)D_00222470 - (u8 *)D_0021EA8C);
    D_0021EA8C->state = 0xFF;
    for (moby = D_0021EA8C; moby < D_00222470; moby++) {
        if (!(moby->state & 0x80)) {
            moby->state = 0xFE;
        }
    }
    sp4 = D_0023FF00.f60;
    moby_pvars_load(first, second, &sp4, D_0021EA88, D_0021EA8C);
    func_L00_005D3318(data + *(s32 *)(data + 0x10), first, &sp0);
    pvar_relocate_pointers(data + *(s32 *)(data + 0x1C), first);
    sp4 = D_0023FF00.f74;
    for (i = 0; i < 0x110; i++) {
        if (D_004C8F48[i] == 0) {
            moby_group_lists[i] = 0;
        }
    }
    func_L00_005D33D8(data + *(s32 *)(data + 8), &sp4, &sp0);
    sp4 = D_0023FF00.f78;
    func_L00_005D3540(data + *(s32 *)(data + 0xC), first, &sp4);
    level_asset_load.f0 = level_asset_load.f4;
    level_asset_load.f4 = -1;
}
