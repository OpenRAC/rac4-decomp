#include "common.h"

extern s32 func_L41_004114B8(void *);
extern s32 func_L41_00411570(void *);
extern void func_L41_004115A8(void *, s32, s32);
extern void func_L41_00412DB8(void *);

/* If the pickup is enabled, resets it when its state is not 0 and sets the pvar timer at +0xE0
   to 30000; when the state is 0 it sets the timer to 30. */
void func_L41_00411660(void *pickup, s32 reset_arg1, s32 reset_arg2) {
    char *pvars;

    if (pickup == 0) {
        return;
    }
    if (*(u8 *)((char *)pickup + 0x20) == 0xFE) {
        return;
    }
    if (*(u8 *)((char *)pickup + 0x20) == 0xFD) {
        return;
    }
    pvars = *(char **)((char *)pickup + 0xAC);
    if (*(u8 *)((char *)pickup + 0x20) == 0xFE) {
        return;
    }
    if (*(u8 *)((char *)pickup + 0x20) == 0xFD) {
        return;
    }
    if (func_L41_00411570(pickup) == 0) {
        return;
    }
    *(s32 *)(pvars + 0xF4) = 1;
    if (func_L41_004114B8(pickup) != 0) {
        func_L41_00412DB8(pickup);
    }
    if (*(u8 *)((char *)pickup + 0x20) != 0) {
        *(s32 *)(pvars + 0xE0) = 0x7530;
        func_L41_004115A8(pickup, reset_arg1, reset_arg2);
    } else {
        *(s32 *)(pvars + 0xE0) = 0x1E;
    }
}
