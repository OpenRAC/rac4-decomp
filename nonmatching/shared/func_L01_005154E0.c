/*
 * SIZE ours 592 / disc 580. The high-tier threshold expression and candidate loop register allocation and branches differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_005154E0 nonmatching/shared/func_L01_005154E0.c --diff
 */
#include "common.h"

typedef struct {
    s32 first;
    s32 second;
    u8 kind;
    u8 tier;
    u8 pad0A[2];
} Choice;

typedef struct {
    u16 active;
    u16 pad02;
    u32 time;
    u32 flags;
} Entry;

extern Choice D_L01_003AC180[];
extern Entry D_001F1400[];
extern s32 D_00171B4C;
extern u32 D_0021DA70;
extern void func_0045DC60(s32, s32);
extern s32 func_00472560(s32);

/* Activate eligible choices and select a tier entry, preferring expired entries. */
void func_L01_005154E0(u8 *object, s32 difficulty)
{
    s32 candidates[42];
    s32 *next;
    u8 *state = *(u8 **)(object + 0xAC);
    s32 tier;
    Choice *choice;
    s32 count;
    s32 i;
    u32 time;

    if (difficulty == 0)
        tier = 6;
    else if (difficulty < 3)
        tier = 5;
    else if (difficulty < 7)
        tier = 4;
    else if (difficulty < 12)
        tier = 3;
    else
        tier = D_00171B4C < 15000 ? 1 : 2;

    for (choice = D_L01_003AC180; choice < D_L01_003AC180 + 42; choice++) {
        if (choice->kind == 0 && D_001F1400[choice->first].active == 0) {
            func_0045DC60((s16)choice->first, (s16)choice->second);
            *(s32 *)(state + 0xC) = 1;
        }
    }

    time = D_0021DA70;
    next = candidates;
    count = 0;
    choice = D_L01_003AC180;
    for (i = 0; i < 42; i++, choice++) {
        if (choice->kind == 2 && choice->tier == tier) {
            Entry *entry = &D_001F1400[choice->second];
            if (entry->active == 0 || time - entry->time >= 3600) {
                entry->active = 0;
                count++;
                *next++ = i;
            }
        }
    }
    if (count == 0) {
        next = candidates;
        choice = D_L01_003AC180;
        for (i = 0; i < 42; i++, choice++) {
            if (choice->kind == 2 && choice->tier == tier) {
                Entry *entry = &D_001F1400[choice->second];
                count++;
                *next++ = i;
                entry->active = 0;
            }
        }
    }
    if (count != 0) {
        choice = &D_L01_003AC180[candidates[func_00472560(count)]];
        func_0045DC60((s16)choice->first, (s16)choice->second);
        *(s32 *)(state + 0xC) = 1;
    }
}
