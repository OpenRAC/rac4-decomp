#include "common.h"
typedef unsigned int u128 __attribute__((mode(TI)));
void func_L05_004675C0(s32, u128, u8, s32, s32);
/* Calls the vehicle's shell routine with the request's target and color when the hero is in a
   vehicle. */
void func_L05_0046A770(u8 *request, s32 a1, s32 a2) {
    u8 *hero = *(u8 **)(request + 0x18);
    u8 *vehicle = *(u8 **)(hero + 0x2EF4);
    if (vehicle != 0) {
        func_L05_004675C0(*(s32 *)(vehicle + 0x2B0), *(u128 *)(request + 0x40), request[7], a2, *(s32 *)(request + 0x30));
    }
}
