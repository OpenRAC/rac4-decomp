/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/resident_data.h"
#define FIELD(base, type, offset) (*(type *)((u8 *)(base) + (offset)))
void *func_0046C1F0(s32, s32);
void func_0047C2F0(void *, s32);
void func_L01_003C9C18(void *);
void func_L01_003C9FD8(void *);
extern s32 current_level;
extern s16 D_003BAD20[];

/* Allocate and initialize one or two actors for an allowed indexed item. */
void *func_L01_003C9D50(s32 number, u8 arg1, u8 arg2, u8 arg3, u8 arg4, s32 second_number) {
    s32 level_slot;
    void *moby;
    void *vars;
    void *second;
    if (number == -1)
        goto failed;
    level_slot = current_level % 20;
    if (number >= 26) {
        if (number < D_003BAD20[level_slot])
            return 0;
        if (number > D_003BAD20[level_slot + 1])
            return 0;
    }
    moby = func_0046C1F0(3950, 144);
    if (!moby) {
    failed:
        return 0;
    }
    vars = FIELD(moby, void *, 0xAC);
    func_0047C2F0(moby, 0);
    FIELD(vars, s32, 0x6C) = number;
    FIELD(vars, u8, 0x71) = arg1;
    FIELD(vars, u8, 0x72) = arg2;
    FIELD(vars, u8, 0x7C) = arg3;
    FIELD(vars, u8, 0x7D) = arg4;
    FIELD(vars, u8, 0x70) = 1;
    FIELD(vars, s32, 0x74) = -1;
    FIELD(vars, u8, 0x7F) = 0;
    FIELD(vars, u8, 0x7E) = 0;
    FIELD(vars, u8, 0x80) = 0;
    FIELD(vars, s8, 0x73) = -1;
    FIELD(vars, s32, 0x88) = -1;
    FIELD(vars, s32, 0x78) = -1;
    FIELD(vars, void *, 0x84) = 0;
    if (second_number != -1) {
        second = func_0046C1F0(3950, 144);
        FIELD(vars, void *, 0x84) = second;
        if (second) {
            vars = FIELD(second, void *, 0xAC);
            func_0047C2F0(second, 0);
            FIELD(vars, u8, 0x70) = 1;
            FIELD(vars, void *, 0x84) = 0;
            FIELD(vars, u8, 0x7F) = 0;
            FIELD(vars, u8, 0x7E) = 0;
            FIELD(vars, u8, 0x80) = 0;
            FIELD(vars, s32, 0x78) = FIELD(vars, s32, 0x88) = FIELD(vars, s8, 0x73) = -1;
            FIELD(vars, s32, 0x6C) = second_number;
        }
    }
    func_L01_003C9C18(moby);
    func_L01_003C9FD8(moby);
    return moby;
}
