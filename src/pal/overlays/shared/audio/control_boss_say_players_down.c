/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32; typedef s64 M2C_UNK64;
typedef long long s128; typedef unsigned long long u128;
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))
#define M2C_R5900_PAND(a,b) __builtin_pand((u128)(a),(u128)(b))
#define M2C_R5900_POR(a,b) __builtin_por((u128)(a),(u128)(b))
#define M2C_R5900_PCPYLD(a,b) __builtin_pcpyld((u128)(a),(u128)(b))
#define M2C_R5900_PEXTLW(a,b) __builtin_pextlw((u128)(a),(u128)(b))
#define M2C_R5900_PEXTUW(a,b) __builtin_pextuw((u128)(a),(u128)(b))
#define M2C_R5900_PROT3W(a) __builtin_prot3w((u128)(a))
typedef char m2c_fpr_width[(sizeof(f32)==4)?1:-1];

M2C_UNK message_request_pal(s32, s32, s32, s32, f32, f32, f32, f32); /* extern */
s32 rand_pick_no_repeat(void *, s32, s32, s32);       /* extern */
extern s32 game_frame_count;

/* Has the boss say one of two lines, only while the time of this set is still zero or less, so
   usually once. */
void control_boss_say_players_down(void *moby) {
    s32 temp_2;
    void *temp_16;

    temp_16 = M2C_FIELD(moby, void **, 0xAC);
    if (M2C_FIELD(temp_16, s32 *, 0x250) <= 0) {
        temp_2 = rand_pick_no_repeat((void *)((unsigned char *)(temp_16) + (588)), 2, 11020, 11021);
        M2C_FIELD(temp_16, s32 *, 0x218) = temp_2;
        if (temp_2 >= 0) {
            M2C_FIELD(temp_16, s32 *, 0x250) = (s32) game_frame_count;
            M2C_FIELD(temp_16, s32 *, 0x21C) = (s32) game_frame_count;
            message_request_pal((s16) M2C_FIELD(temp_16, s32 *, 0x218), 4294967295, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
