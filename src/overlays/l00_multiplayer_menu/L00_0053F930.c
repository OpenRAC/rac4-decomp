/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_00503B20 (src/levels/39_multiplayer_menu/L39_005013E0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern void func_L00_0053EE08(u64 *data, void *ks1, void *ks2, void *ks3);
extern void func_L00_0053EFB8(u64 *data, void *ks1, void *ks2, void *ks3);

/* OpenSSL's DES_ede3_cbc_encrypt (DES_LONG is 64-bit here) */
void func_L00_0053F930(u8 *input, u8 *output, long length, void *ks1, void *ks2, void *ks3, u8 *ivec, s32 enc) {
    u64 tin0, tin1, tout0, tout1, xor0, xor1;
    u8 *in;
    u8 *out;
    u64 tin[2];
    u8 *iv;

    in = input;
    out = output;
    iv = ivec;

    if (enc) {
        tout0 = *(iv++);
        tout0 |= (u64)*(iv++) << 8;
        tout0 |= (u64)*(iv++) << 16;
        tout0 |= (u64)*(iv++) << 24;
        tout1 = *(iv++);
        tout1 |= (u64)*(iv++) << 8;
        tout1 |= (u64)*(iv++) << 16;
        tout1 |= (u64)*(iv++) << 24;
        for (length -= 8; length >= 0; length -= 8) {
            tin0 = *(in++);
            tin0 |= (u64)*(in++) << 8;
            tin0 |= (u64)*(in++) << 16;
            tin0 |= (u64)*(in++) << 24;
            tin1 = *(in++);
            tin1 |= (u64)*(in++) << 8;
            tin1 |= (u64)*(in++) << 16;
            tin1 |= (u64)*(in++) << 24;
            tin0 ^= tout0;
            tin1 ^= tout1;
            tin[0] = tin0;
            tin[1] = tin1;
            func_L00_0053EE08(tin, ks1, ks2, ks3);
            tout0 = tin[0];
            tout1 = tin[1];
            *(out++) = (u8)(tout0 & 0xff);
            *(out++) = (u8)((tout0 >> 8) & 0xff);
            *(out++) = (u8)((tout0 >> 16) & 0xff);
            *(out++) = (u8)((tout0 >> 24) & 0xff);
            *(out++) = (u8)(tout1 & 0xff);
            *(out++) = (u8)((tout1 >> 8) & 0xff);
            *(out++) = (u8)((tout1 >> 16) & 0xff);
            *(out++) = (u8)((tout1 >> 24) & 0xff);
        }
        if (length != -8) {
            in += length + 8;
            tin0 = tin1 = 0;
            switch (length + 8) {
            case 8: tin1 = (u64)*(--in) << 24;
            case 7: tin1 |= (u64)*(--in) << 16;
            case 6: tin1 |= (u64)*(--in) << 8;
            case 5: tin1 |= *(--in);
            case 4: tin0 = (u64)*(--in) << 24;
            case 3: tin0 |= (u64)*(--in) << 16;
            case 2: tin0 |= (u64)*(--in) << 8;
            case 1: tin0 |= *(--in);
            }
            tin0 ^= tout0;
            tin1 ^= tout1;
            tin[0] = tin0;
            tin[1] = tin1;
            func_L00_0053EE08(tin, ks1, ks2, ks3);
            tout0 = tin[0];
            tout1 = tin[1];
            *(out++) = (u8)(tout0 & 0xff);
            *(out++) = (u8)((tout0 >> 8) & 0xff);
            *(out++) = (u8)((tout0 >> 16) & 0xff);
            *(out++) = (u8)((tout0 >> 24) & 0xff);
            *(out++) = (u8)(tout1 & 0xff);
            *(out++) = (u8)((tout1 >> 8) & 0xff);
            *(out++) = (u8)((tout1 >> 16) & 0xff);
            *(out++) = (u8)((tout1 >> 24) & 0xff);
        }
        iv = ivec;
        *(iv++) = (u8)(tout0 & 0xff);
        *(iv++) = (u8)((tout0 >> 8) & 0xff);
        *(iv++) = (u8)((tout0 >> 16) & 0xff);
        *(iv++) = (u8)((tout0 >> 24) & 0xff);
        *(iv++) = (u8)(tout1 & 0xff);
        *(iv++) = (u8)((tout1 >> 8) & 0xff);
        *(iv++) = (u8)((tout1 >> 16) & 0xff);
        *(iv++) = (u8)((tout1 >> 24) & 0xff);
    } else {
        u64 t0, t1;

        xor0 = *(iv++);
        xor0 |= (u64)*(iv++) << 8;
        xor0 |= (u64)*(iv++) << 16;
        xor0 |= (u64)*(iv++) << 24;
        xor1 = *(iv++);
        xor1 |= (u64)*(iv++) << 8;
        xor1 |= (u64)*(iv++) << 16;
        xor1 |= (u64)*(iv++) << 24;
        for (length -= 8; length >= 0; length -= 8) {
            tin0 = *(in++);
            tin0 |= (u64)*(in++) << 8;
            tin0 |= (u64)*(in++) << 16;
            tin0 |= (u64)*(in++) << 24;
            tin1 = *(in++);
            tin1 |= (u64)*(in++) << 8;
            tin1 |= (u64)*(in++) << 16;
            tin1 |= (u64)*(in++) << 24;
            t0 = tin0;
            t1 = tin1;
            tin[0] = tin0;
            tin[1] = tin1;
            func_L00_0053EFB8(tin, ks1, ks2, ks3);
            tout0 = tin[0];
            tout1 = tin[1];
            tout0 ^= xor0;
            tout1 ^= xor1;
            *(out++) = (u8)(tout0 & 0xff);
            *(out++) = (u8)((tout0 >> 8) & 0xff);
            *(out++) = (u8)((tout0 >> 16) & 0xff);
            *(out++) = (u8)((tout0 >> 24) & 0xff);
            *(out++) = (u8)(tout1 & 0xff);
            *(out++) = (u8)((tout1 >> 8) & 0xff);
            *(out++) = (u8)((tout1 >> 16) & 0xff);
            *(out++) = (u8)((tout1 >> 24) & 0xff);
            xor0 = t0;
            xor1 = t1;
        }
        if (length != -8) {
            tin0 = *(in++);
            tin0 |= (u64)*(in++) << 8;
            tin0 |= (u64)*(in++) << 16;
            tin0 |= (u64)*(in++) << 24;
            tin1 = *(in++);
            tin1 |= (u64)*(in++) << 8;
            tin1 |= (u64)*(in++) << 16;
            tin1 |= (u64)*(in++) << 24;
            t0 = tin0;
            t1 = tin1;
            tin[0] = tin0;
            tin[1] = tin1;
            func_L00_0053EFB8(tin, ks1, ks2, ks3);
            tout0 = tin[0];
            tout1 = tin[1];
            tout0 ^= xor0;
            tout1 ^= xor1;
            out += length + 8;
            switch (length + 8) {
            case 8: *(--out) = (u8)((tout1 >> 24) & 0xff);
            case 7: *(--out) = (u8)((tout1 >> 16) & 0xff);
            case 6: *(--out) = (u8)((tout1 >> 8) & 0xff);
            case 5: *(--out) = (u8)(tout1 & 0xff);
            case 4: *(--out) = (u8)((tout0 >> 24) & 0xff);
            case 3: *(--out) = (u8)((tout0 >> 16) & 0xff);
            case 2: *(--out) = (u8)((tout0 >> 8) & 0xff);
            case 1: *(--out) = (u8)(tout0 & 0xff);
            }
            xor0 = t0;
            xor1 = t1;
        }
        iv = ivec;
        *(iv++) = (u8)(xor0 & 0xff);
        *(iv++) = (u8)((xor0 >> 8) & 0xff);
        *(iv++) = (u8)((xor0 >> 16) & 0xff);
        *(iv++) = (u8)((xor0 >> 24) & 0xff);
        *(iv++) = (u8)(xor1 & 0xff);
        *(iv++) = (u8)((xor1 >> 8) & 0xff);
        *(iv++) = (u8)((xor1 >> 16) & 0xff);
        *(iv++) = (u8)((xor1 >> 24) & 0xff);
    }
    tin[0] = tin[1] = 0;
}
