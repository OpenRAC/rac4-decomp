/* cflags: -ffast-math */
#include "common.h"
#include "names/game_data.h"
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Type1;

typedef struct {
    u8 pad0[0x24];
    Type1 *f24;
    u8 pad28[0x69 - 0x28];
    s8 f69;
    u8 pad6A[0x70 - 0x6A];
    f32 f70;
} Type2;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0x80 - 0x78];
    s16 f80;
    u8 pad82[0x1F0 - 0x82];
    Type2 *f1F0;
} Type3;

typedef struct {
    u8 pad0[0x50];
    u8 f50;
    u8 f51;
} Type4;

extern u32 moby_array;
extern u32 moby_list_start;
extern Type3 level_load_state;
extern Type4 D_003289E8;

extern void func_00470870(u32 arg);
extern s32 func_004F4D28(void);

/* Updates the transition scene for a frame and returns 1 when it may end. Near the end of a
   final scene it shrinks and fades out the first object. */
s32 func_004F5B50(s32 allow_end)
{
    u32 moby_address;
    s32 done;
    f32 fraction;
    Type2 *moby;

    moby_address = moby_array;
    done = 0;
    while (moby_address < moby_list_start) {
        func_00470870(moby_address);
        moby_address += 0x100;
    }
    D_003289E8.f50 = func_004F4D28();
    if (D_003289E8.f50 != 0 && allow_end != 0) {
        done = D_003289E8.f51 != 0;
    }
    if (D_003289E8.f51 != 0 && level_load_state.f80 - 0x50 < level_load_state.f74) {
        fraction = (f32)(level_load_state.f80 - level_load_state.f74 - 4) * 0.013157895f;
        fraction = fraction < 0.0f ? 0.0f : fraction;
        moby = level_load_state.f1F0;
        moby->f70 = moby->f24->f24 * fraction;
        moby->f69 = -0x80 - (s32)(fraction * 128.0f);
    }
    return done;
}
