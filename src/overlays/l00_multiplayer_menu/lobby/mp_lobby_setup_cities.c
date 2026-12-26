#include "common.h"
#include "names/levels.h"

extern s32 func_15DB80(s32, s32);
extern s32 mp_cities_initialize(s32, s32, s32);
extern s32 mp_cities_bytes(s32);

// On the first call (flag +0x79 clear) take an amount from the +0x2C pool into
// +0x30, store the `mp_cities_initialize` result at +0x54 and raise the flag.
// Returns the stored +0x54 value.
s32 mp_lobby_setup_cities(void *object, s32 param) {
    s32 amount;
    if (*((u8 *)object + 0x79) == 0) {
        amount = mp_cities_bytes(*(s32 *)((u8 *)object + 0x30));
        *(s32 *)((u8 *)object + 0x54) = mp_cities_initialize(func_15DB80(0x28, *(s32 *)((u8 *)object + 0x30)), amount, param);
        *(s32 *)((u8 *)object + 0x2C) -= amount;
        *(s32 *)((u8 *)object + 0x30) += amount;
        *((u8 *)object + 0x79) = 1;
    }
    return *(s32 *)((u8 *)object + 0x54);
}
