#include "common.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 p0[0x14];
    s32 f14;
    s32 *f18;
    s32 f1C;
} Sub_464648;

typedef struct {
    s32 f0;
    s32 f4;
    u8 p8[0x8];
    Sub_464648 f10;
} Block_464648;

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    u8 pA[0x2];
    s32 fC;
    u128 f10[4];
    s32 f50[1];
} Header_464648;

typedef struct {
    u8 p0[0x6];
    u8 f6;
} Model_464648;

typedef struct {
    u8 p0[0x24];
    Model_464648 *f24;
    u8 p28[0xA];
    s16 f32;
    u16 f34;
    u8 p36[0x2];
    u64 f38;
    void *f40;
    u8 p44[0x20];
    u8 f64;
    u8 f65;
    u8 f66;
    u8 p67[0x31];
    s32 f98;
    u8 p9C[0x10];
    void *fAC;
    u8 pB0[0x4];
    s16 fB4;
} Object_464648;

typedef struct {
    u8 p0[0x38];
    u64 f38;
} Colour_464648;

typedef struct {
    u8 p0[0x2EF0];
    Colour_464648 *f2EF0;
} Level_464648;

typedef struct {
    u8 p0[0x78];
    s32 f78;
    u8 p7C[0x4];
    s16 f80;
    u8 p82[0x2];
    s16 f84;
    u8 p86[0x2];
    s16 f88;
    u8 p8A[0xA];
    u8 *f94;
    u8 p98[0x10];
    void *fA8;
    Header_464648 *fAC;
    u8 pB0[0x1C];
    s16 fCC;
    s16 fCE;
    u8 pD0[0x120];
    Object_464648 *f1F0[1];
} State_464648;

extern s32 D_001170D0[];
extern State_464648 level_load_state;
extern u128 D_00237130[];
extern Level_464648 *hero_list[];
u8 D_0021F150__pal = 0;
extern void func_004E8378(const void *packet);
extern u32 func_0046A500(const void *, void *);
extern Object_464648 *func_0046C1F0(s32 classId, s32 flags);

/* Load the current level header: copy its counters and colours and spawn one object per block. */
void func_00464648(void)
{
    State_464648 *state = &level_load_state;
    Header_464648 *header;
    s32 i;

    func_004E8378(D_001170D0);
    func_0046A500(state->fA8, state->fAC);
    header = state->fAC;
    state->f78 = 0;
    state->f80 = header->f0;
    state->f84 = header->f2;
    state->f88 = header->f8;
    state->f94 = (u8 *)header + header->fC;
    if (header->f4 != 0) {
        if (header->f6 < 7) {
            header->f4 += 5;
        }
        header->f4++;
        header->f6++;
        state->fCC = header->f4;
        state->fCE = header->f6;
    }
    if (D_0021F150__pal == 0) {
        D_00237130[0] = header->f10[0];
        D_00237130[1] = header->f10[1];
        D_00237130[2] = header->f10[2];
        D_00237130[3] = header->f10[3];
    } else {
        D_0021F150__pal--;
    }
    for (i = 0; i < level_load_state.f84; i++) {
        Block_464648 *block = (Block_464648 *)((u8 *)header + ((s32 *)header)[i + 0x14]);
        Sub_464648 *sub = &block->f10;
        Object_464648 *object;
        if (sub->f18 != 0) {
            *sub->f18 = 0;
        }
        sub->f14 = 0;
        sub->f1C = (s32)sub + sub->f1C;
        object = level_load_state.f1F0[i];
        if (object == 0) {
            object = func_0046C1F0(block->f0, 0);
            object->f32 = 0x1FF;
            object->f34 |= 6;
            object->f64 = 0xFF;
            object->f65 = 0xFF;
            object->f98 = 0;
            object->fB4 = 0;
            if (hero_list[0] == 0 || hero_list[0]->f2EF0 == 0) {
                object->f38 = 0x38383800000000;
            } else {
                object->f38 = hero_list[0]->f2EF0->f38;
            }
            if (object->f24->f6 != 0) {
                object->f66 = 0x18;
            }
            level_load_state.f1F0[i] = object;
        }
        object->fAC = (u8 *)header + block->f4;
        object->f40 = sub;
    }
}
