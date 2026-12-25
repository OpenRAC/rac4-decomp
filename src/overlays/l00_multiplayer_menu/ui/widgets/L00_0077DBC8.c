#include "common.h"

extern void *D_0021DDCC;

/* Returns the pad analog value at +0x100, scaled from -1..1 to a signed byte. */
s32 func_L00_0077DBC8(void) {
    f32 value = *(f32 *)((u8 *)D_0021DDCC + 0x100);
    return (s8)(s32)(value * 127.0f);
}

/* Returns the pad analog value at +0x104, scaled from -1..1 to a signed byte. */
s32 func_L00_0077DBF8(void) {
    f32 value = *(f32 *)((u8 *)D_0021DDCC + 0x104);
    return (s8)(s32)(value * 127.0f);
}

/* Returns the pad analog value at +0x108, scaled from -1..1 to a signed byte. */
s32 func_L00_0077DC28(void) {
    f32 value = *(f32 *)((u8 *)D_0021DDCC + 0x108);
    return (s8)(s32)(value * 127.0f);
}

/* Returns the pad analog value at +0x10C, scaled from -1..1 to a signed byte. */
s32 func_L00_0077DC58(void) {
    f32 value = *(f32 *)((u8 *)D_0021DDCC + 0x10C);
    return (s8)(s32)(value * 127.0f);
}
