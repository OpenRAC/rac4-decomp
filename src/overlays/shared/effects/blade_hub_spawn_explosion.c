/* cflags: -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32; typedef s64 M2C_UNK64;
typedef int solver_s128 __attribute__((mode(TI)));
typedef unsigned int solver_u128 __attribute__((mode(TI)));
typedef solver_s128 s128; typedef solver_u128 u128;
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))
#define M2C_R5900_PAND(a,b) __builtin_pand((u128)(a),(u128)(b))
#define M2C_R5900_POR(a,b) __builtin_por((u128)(a),(u128)(b))
#define M2C_R5900_PCPYLD(a,b) __builtin_pcpyld((u128)(a),(u128)(b))
#define M2C_R5900_PEXTLW(a,b) __builtin_pextlw((u128)(a),(u128)(b))
#define M2C_R5900_PEXTUW(a,b) __builtin_pextuw((u128)(a),(u128)(b))
#define M2C_R5900_PROT3W(a) __builtin_prot3w((u128)(a))

M2C_UNK func_003C64F8(s128, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s128); /* extern */
M2C_UNK func_005D9CE8(M2C_UNK, M2C_UNK, s32);       /* extern */
s32 func_L00_005A00F8();                            /* extern */
extern s32 game_state;
extern s128 zero_vector;

/* Spawns an effect, probably an explosion, at the given point and starts sound or event 2 on the
   moby, with flag 0x110 when `game_state` is 1 or func_L00_005A00F8 returns nonzero. */
void blade_hub_spawn_explosion(s32 moby, s128 *point) {
    func_003C64F8(*point, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, zero_vector);
    if ((game_state == 1) || (func_L00_005A00F8() != 0)) {
        func_005D9CE8(2, 0x110, moby);
        return;
    }
    func_005D9CE8(2, 0, moby);
}
