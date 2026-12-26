#include "common.h"
#include "names/levels.h"

/* Stores the address of the key buffer release routine at +8 of the record and returns 0. */
s32 hmac_method_set_release(void *method) {
    extern void D_005313A0(void);
    *(u32*)((u8*)method + 8) = (u32)&D_005313A0;
    return 0;
}
