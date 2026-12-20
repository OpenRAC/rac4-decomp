/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_00503360 (src/levels/39_multiplayer_menu/L39_005013E0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

/* Log: DES_ncbc_encrypt, from OpenSSL/libdes (DES_LONG is u64 here).
 * First draft (in/out as params): 119 diff. Local in/out copied from input/output
 * params (libdes style) -> 12 diff (only $t5/$t6 temp swap). Declaration order of the
 * locals (in,out first, then tin, xor, tout) -> MATCH. ee29 file: permuter unavailable. */
extern void func_L00_0053D918(u64 *, u64 *, s32);

/* OpenSSL's DES_ncbc_encrypt (DES_LONG is 64-bit here) */
void func_L00_0053F170(u8 *input, u8 *output, long length, void *schedule, u8 *ivec, s32 enc) {
    u8 *in, *out;
    u64 tin0, tin1;
    u64 xor0, xor1;
    u64 tout0, tout1;
    long l = length;
    u64 tin[2];
    u8 *iv;

    in = input;
    out = output;
    iv = ivec;
    if (enc) {
        tout0 = *iv++;
        tout0 |= (u64)*iv++ << 8;
        tout0 |= (u64)*iv++ << 16;
        tout0 |= (u64)*iv++ << 24;
        tout1 = *iv++;
        tout1 |= (u64)*iv++ << 8;
        tout1 |= (u64)*iv++ << 16;
        tout1 |= (u64)*iv++ << 24;
        for (l -= 8; l >= 0; l -= 8) {
            tin0 = *in++;
            tin0 |= (u64)*in++ << 8;
            tin0 |= (u64)*in++ << 16;
            tin0 |= (u64)*in++ << 24;
            tin1 = *in++;
            tin1 |= (u64)*in++ << 8;
            tin1 |= (u64)*in++ << 16;
            tin1 |= (u64)*in++ << 24;
            tin0 ^= tout0;
            tin[0] = tin0;
            tin1 ^= tout1;
            tin[1] = tin1;
            func_L00_0053D918(tin, schedule, 1);
            tout0 = tin[0];
            *out++ = (u8)(tout0 & 0xff);
            *out++ = (u8)((tout0 >> 8) & 0xff);
            *out++ = (u8)((tout0 >> 16) & 0xff);
            *out++ = (u8)((tout0 >> 24) & 0xff);
            tout1 = tin[1];
            *out++ = (u8)(tout1 & 0xff);
            *out++ = (u8)((tout1 >> 8) & 0xff);
            *out++ = (u8)((tout1 >> 16) & 0xff);
            *out++ = (u8)((tout1 >> 24) & 0xff);
        }
        if (l != -8) {
            in += l + 8;
            tin0 = tin1 = 0;
            switch (l + 8) {
            case 8: tin1 = (u64)*(--in) << 24;
            case 7: tin1 |= (u64)*(--in) << 16;
            case 6: tin1 |= (u64)*(--in) << 8;
            case 5: tin1 |= (u64)*(--in);
            case 4: tin0 = (u64)*(--in) << 24;
            case 3: tin0 |= (u64)*(--in) << 16;
            case 2: tin0 |= (u64)*(--in) << 8;
            case 1: tin0 |= (u64)*(--in);
            }
            tin0 ^= tout0;
            tin[0] = tin0;
            tin1 ^= tout1;
            tin[1] = tin1;
            func_L00_0053D918(tin, schedule, 1);
            tout0 = tin[0];
            *out++ = (u8)(tout0 & 0xff);
            *out++ = (u8)((tout0 >> 8) & 0xff);
            *out++ = (u8)((tout0 >> 16) & 0xff);
            *out++ = (u8)((tout0 >> 24) & 0xff);
            tout1 = tin[1];
            *out++ = (u8)(tout1 & 0xff);
            *out++ = (u8)((tout1 >> 8) & 0xff);
            *out++ = (u8)((tout1 >> 16) & 0xff);
            *out++ = (u8)((tout1 >> 24) & 0xff);
        }
        iv = ivec;
        *iv++ = (u8)(tout0 & 0xff);
        *iv++ = (u8)((tout0 >> 8) & 0xff);
        *iv++ = (u8)((tout0 >> 16) & 0xff);
        *iv++ = (u8)((tout0 >> 24) & 0xff);
        *iv++ = (u8)(tout1 & 0xff);
        *iv++ = (u8)((tout1 >> 8) & 0xff);
        *iv++ = (u8)((tout1 >> 16) & 0xff);
        *iv++ = (u8)((tout1 >> 24) & 0xff);
    } else {
        xor0 = *iv++;
        xor0 |= (u64)*iv++ << 8;
        xor0 |= (u64)*iv++ << 16;
        xor0 |= (u64)*iv++ << 24;
        xor1 = *iv++;
        xor1 |= (u64)*iv++ << 8;
        xor1 |= (u64)*iv++ << 16;
        xor1 |= (u64)*iv++ << 24;
        for (l -= 8; l >= 0; l -= 8) {
            tin0 = *in++;
            tin0 |= (u64)*in++ << 8;
            tin0 |= (u64)*in++ << 16;
            tin0 |= (u64)*in++ << 24;
            tin[0] = tin0;
            tin1 = *in++;
            tin1 |= (u64)*in++ << 8;
            tin1 |= (u64)*in++ << 16;
            tin1 |= (u64)*in++ << 24;
            tin[1] = tin1;
            func_L00_0053D918(tin, schedule, 0);
            tout0 = tin[0] ^ xor0;
            tout1 = tin[1] ^ xor1;
            *out++ = (u8)(tout0 & 0xff);
            *out++ = (u8)((tout0 >> 8) & 0xff);
            *out++ = (u8)((tout0 >> 16) & 0xff);
            *out++ = (u8)((tout0 >> 24) & 0xff);
            *out++ = (u8)(tout1 & 0xff);
            *out++ = (u8)((tout1 >> 8) & 0xff);
            *out++ = (u8)((tout1 >> 16) & 0xff);
            *out++ = (u8)((tout1 >> 24) & 0xff);
            xor0 = tin0;
            xor1 = tin1;
        }
        if (l != -8) {
            tin0 = *in++;
            tin0 |= (u64)*in++ << 8;
            tin0 |= (u64)*in++ << 16;
            tin0 |= (u64)*in++ << 24;
            tin[0] = tin0;
            tin1 = *in++;
            tin1 |= (u64)*in++ << 8;
            tin1 |= (u64)*in++ << 16;
            tin1 |= (u64)*in++ << 24;
            tin[1] = tin1;
            func_L00_0053D918(tin, schedule, 0);
            tout0 = tin[0] ^ xor0;
            tout1 = tin[1] ^ xor1;
            out += l + 8;
            switch (l + 8) {
            case 8: *(--out) = (u8)((tout1 >> 24) & 0xff);
            case 7: *(--out) = (u8)((tout1 >> 16) & 0xff);
            case 6: *(--out) = (u8)((tout1 >> 8) & 0xff);
            case 5: *(--out) = (u8)(tout1 & 0xff);
            case 4: *(--out) = (u8)((tout0 >> 24) & 0xff);
            case 3: *(--out) = (u8)((tout0 >> 16) & 0xff);
            case 2: *(--out) = (u8)((tout0 >> 8) & 0xff);
            case 1: *(--out) = (u8)(tout0 & 0xff);
            }
            xor0 = tin0;
            xor1 = tin1;
        }
        iv = ivec;
        *iv++ = (u8)(xor0 & 0xff);
        *iv++ = (u8)((xor0 >> 8) & 0xff);
        *iv++ = (u8)((xor0 >> 16) & 0xff);
        *iv++ = (u8)((xor0 >> 24) & 0xff);
        *iv++ = (u8)(xor1 & 0xff);
        *iv++ = (u8)((xor1 >> 8) & 0xff);
        *iv++ = (u8)((xor1 >> 16) & 0xff);
        *iv++ = (u8)((xor1 >> 24) & 0xff);
    }
    tin0 = tin1 = tout0 = tout1 = xor0 = xor1 = 0;
    tin[0] = tin[1] = 0;
}
