#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *first_player_pad;

/* Returns the pad analog value at +0x100, scaled from -1..1 to a signed byte. */
s32 mp_pad_get_first_stick_x(void) {
    f32 value = *(f32 *)((u8 *)first_player_pad + 0x100);
    return (s8)(s32)(value * 127.0f);
}

/* Returns the pad analog value at +0x104, scaled from -1..1 to a signed byte. */
s32 mp_pad_get_first_stick_y(void) {
    f32 value = *(f32 *)((u8 *)first_player_pad + 0x104);
    return (s8)(s32)(value * 127.0f);
}

/* Returns the pad analog value at +0x108, scaled from -1..1 to a signed byte. */
s32 mp_pad_get_second_stick_x(void) {
    f32 value = *(f32 *)((u8 *)first_player_pad + 0x108);
    return (s8)(s32)(value * 127.0f);
}

/* Returns the pad analog value at +0x10C, scaled from -1..1 to a signed byte. */
s32 mp_pad_get_second_stick_y(void) {
    f32 value = *(f32 *)((u8 *)first_player_pad + 0x10C);
    return (s8)(s32)(value * 127.0f);
}
