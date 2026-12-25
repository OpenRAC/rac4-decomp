/* cflags: @ee296 @eeas -O2 -G0 */
/* PAL near miss. BYTES 154/6552 (65 words differ).
 * Check: python3 tools/check_func.py --version pal func_L00_00561A48 nonmatching/pal/l00_multiplayer_menu/func_L00_00561A48.c --diff */
#include "common.h"
#include "dnas.h"

typedef s32 (*Reader)(void *, s32);

/* What the header of the protected file says, and how far it has been read. */
typedef struct {
    u8 started;
    u8 pad1[3];
    u32 left;
    s32 f8;
    u8 key[0x20];
    u8 pad2C[0x60];
    u8 f8C;
    u8 digest[0x14];
    u8 padA1[3];
    s32 total;
    s32 length;
    u8 padAC[8];
    s32 size;
    u8 fB8;
    u8 fB9;
    u8 fBA;
    u8 padBB;
    u8 fBC;
    u8 fBD;
    u8 fBE;
    u8 padBF;
    s32 fC0;
} Header;

typedef struct {
    u8 pad0[0xFC];
    s32 files;
    Header header;
    u8 pad1C4[0x209 - 0x1C4];
    u8 f209[0x10];
    u8 pad219[0xE88 - 0x219];
    u8 buffer[0x10000];
    u32 taken;
    u32 filled;
    u8 key[0x10];
    u8 vector[0x10];
    s32 cipher;
    u8 seed[0x10];
    u8 seed_vector[0x10];
    s32 seed_cipher;
    u8 pad10ED8[0x10F00 - 0x10ED8];
    u8 hash[0x40];
    s32 hashed;
    Reader read;
} State;

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_0055CEC0(s32, s32, s32, u32);
extern s32 func_0011A2DC(const void *, const void *, u32);
extern s32 func_L00_00558100(void *);
extern s32 func_L00_00559D68(void);
extern void func_L00_0055B718(void *, s32, void *, s32, s32);
extern s32 func_L00_0055BC50(void *, u32, void *, void *);
extern s32 func_L00_0055C4B8(void *, void *, s32 *);
extern s32 func_L00_0055C550(s32);
extern s32 func_L00_0055C780(void *, void *, s32 *);
extern s32 func_L00_0055C818(s32);
extern s32 func_L00_0055D148(void *, u32, void *, void *);
extern s32 func_L00_0055D1A8(void *, u32, void *, void *);
extern s32 func_L00_005633E0(u8 *, u32);
extern State D_004774A8;
extern u8 D_004B0F18[];
extern u8 D_004B0F30[];
extern u8 D_004B0F48[];
extern u8 D_004B0F60[];
extern u8 D_004B0F78[];
extern u8 D_004B0F90[];
extern u8 D_004B0FA8[];
extern u8 D_004B0FC0[];

/* Overwrite size bytes at p with random ones. */
static __inline__ void fill_random(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = (u32)((f32)func_L00_00559D68() / 2147483647.0f * 256.0f);
    }
}

static __inline__ void copy_bytes(u8 *to, u8 *from, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        to[i] = from[i];
    }
}

static __inline__ void copy_bytes_int(u8 *to, u8 *from, s32 size) {
    s32 i;

    for (i = 0; i < size; i++) {
        to[i] = from[i];
    }
}

static __inline__ void clear_bytes(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = 0;
    }
}

/* Reads size bytes of the protected file into to: reads and checks the header in front of each file first, hands out what
 * was read ahead, then decrypts the rest, and compares the digest behind the file. Returns size, or a negative error. */
s32 func_L00_00561A48(u8 *start, u32 size) {
    u8 tail[0x80];
    u8 plain[0x80];
    u8 scratch[0x80];
    u8 secret[0x20];
    u8 seed[0x20];
    u8 key[0x20];
    u32 word;
    u32 count;
    u32 second;
    u32 first;
    State *state = &D_004774A8;
    u32 left = size;
    u8 *to = start;
    u8 *id = state->f209;
    u8 *p;
    u8 *label;
    u8 *tag;
    s32 result;
    u32 third;
    u32 i;
    s32 total;
    s32 pad;

    while (left != 0) {
        Header *header = &state->header;

        DNAS_BEGIN(func_L00_00561A48, 0, func_L00_0055CEC0);
        tag = D_004B0F78;
        copy_bytes(id, tag, 0x10);
        DNAS_END(func_L00_00561A48, 0, func_L00_0055CEC0);
        if (header->started == 0) {
            DNAS_BEGIN(func_L00_00561A48, 1, func_L00_0055CEC0);
            header->started = 1;
            p = state->buffer + state->filled;
            if ((result = state->read(p, 0x80)) != 0x80) {
                goto error;
            }
            state->filled += 0x80;
            p += 0x80;
            if ((result = state->read(p, 0x80)) != 0x80) {
                goto error;
            }
            state->filled += 0x80;
            p += 0x80;
            if ((result = state->read(scratch, 0x80)) != 0x80) {
                goto error;
            }
            if ((result = state->read(p, 0x80)) != 0x80) {
                goto error;
            }
            state->filled += 0x80;
            p += 0x80;
            for (i = 0; i < 0x20; i++) {
                seed[i] = (u32)((f32)func_L00_00559D68() / 2147483647.0f * 256.0f);
            }
            DNAS_END(func_L00_00561A48, 1, func_L00_0055CEC0);
            DNAS_BEGIN(func_L00_00561A48, 2, func_L00_0055CEC0);
            result = func_L00_00558100(secret);
            if (result != 0) {
                goto error;
            }
            label = plain;
            copy_bytes(label, seed, 0x20);
            label += 0x20;
            tag = D_004B0F90;
            copy_bytes(label, tag, 0x10);
            result = func_L00_0055D148(secret, 0x80, plain, p);
            if (result != 0) {
                goto error;
            }
            state->filled += 0x80;
            p += 0x80;
            fill_random(secret, 0x20);
            DNAS_END(func_L00_00561A48, 2, func_L00_0055CEC0);
            DNAS_BEGIN(func_L00_00561A48, 3, func_L00_0055CEC0);
            copy_bytes(state->seed, seed, 0x10);
            copy_bytes(state->seed_vector, seed + 0x10, 0x10);
            result = func_L00_0055C4B8(state->seed, state->seed_vector, &state->seed_cipher);
            if (result != 0) {
                goto error;
            }
            fill_random(seed, 0x20);
            if ((result = state->read(p, 0x80)) != 0x80) {
                goto error;
            }
            state->filled += 0x80;
            p += 0x80;
            if ((result = state->read(p, 0x80)) != 0x80) {
                goto error;
            }
            state->filled += 0x80;
            p += 0x80;
            if ((result = state->read(p, 0x80)) != 0x80) {
                goto error;
            }
            count = 0x53;
            result = func_L00_0055BC50(p, count, &word, plain);
            if (result != 0) {
                goto error;
            }
            fill_random((u8 *)&count, 4);
            if (func_0011A2DC(label, D_004B0F18, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            copy_bytes(key, plain, 0x20);
            fill_random(plain, 0x80);
            state->filled += 0x80;
            p += 0x80;
            if ((result = state->read(p, 0x200)) != 0x200) {
                goto error;
            }
            state->filled += 0x200;
            p += 0x200;
            DNAS_END(func_L00_00561A48, 3, func_L00_0055CEC0);
            DNAS_BEGIN(func_L00_00561A48, 4, func_L00_0055CEC0);
            result = func_L00_0055D1A8(key, 0x80, p - 0x80, plain);
            if (result != 0) {
                goto error;
            }
            clear_bytes(key, 0x20);
            if (func_0011A2DC(plain + 0xA, D_004B0F30, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            first = plain[0];
            second = plain[4];
            header->fC0 = plain[2];
            third = plain[5];
            fill_random(plain, 0x80);
            DNAS_END(func_L00_00561A48, 4, func_L00_0055CEC0);
            DNAS_BEGIN(func_L00_00561A48, 5, func_L00_0055CEC0);
            result = func_L00_0055BC50(p - 0x580, third, &word, plain);
            if (result != 0) {
                goto error;
            }
            if (func_0011A2DC(plain + 4, D_004B0F60, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            copy_bytes((u8 *)&word, plain, 4);
            fill_random(plain, 0x80);
            if (word != 0x20005) {
                clear_bytes((u8 *)&word, 4);
                goto error;
            }
            clear_bytes((u8 *)&word, 4);
            result = func_L00_0055BC50(p - 0x300, second, &word, plain);
            if (result != 0) {
                goto error;
            }
            fill_random((u8 *)&second, 4);
            if (func_0011A2DC(plain + 0xB, D_004B0F48, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            label = plain;
            copy_bytes((u8 *)&header->length, label, 4);
            label += 8;
            DNAS_END(func_L00_00561A48, 5, func_L00_0055CEC0);
            DNAS_BEGIN(func_L00_00561A48, 6, func_L00_0055CEC0);
            header->fBC = header->fB8 = *label++;
            header->fB9 = *label++;
            header->fBD = header->fBA = *label;
            total = header->fB8 * 0x10 + header->length + 0x10;
            pad = 0x10 - (total & 0xF);
            if (pad == 0x10) {
                pad = 0;
            }
            total += pad;
            header->total = total;
            DNAS_END(func_L00_00561A48, 6, func_L00_0055CEC0);
            DNAS_BEGIN(func_L00_00561A48, 7, func_L00_0055CEC0);
            total = header->length + header->fBA * 0x10 + 0x10;
            pad = 0x10 - (total & 0xF);
            if (pad == 0x10) {
                pad = 0;
            }
            total += pad;
            header->size = total;
            fill_random(plain, 0x80);
            header->fBE = pad;
            result = func_L00_0055BC50(scratch, first, &word, plain);
            if (result != 0) {
                goto error;
            }
            fill_random((u8 *)&first, 4);
            fill_random(scratch, 0x80);
            if (func_0011A2DC(plain + 0x20, D_004B0FA8, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            copy_bytes(header->key, plain, 0x20);
            DNAS_END(func_L00_00561A48, 7, func_L00_0055CEC0);
            DNAS_BEGIN(func_L00_00561A48, 8, func_L00_0055CEC0);
            copy_bytes_int(state->key, header->key, 0x10);
            copy_bytes_int(state->vector, header->key + 0x10, 0x10);
            fill_random(plain, 0x80);
            fill_random(scratch, 0x80);
            fill_random(header->key, 0x20);
            result = func_L00_0055C780(state->key, state->vector, &state->cipher);
            if (result != 0) {
                goto error;
            }
            fill_random(state->key, 0x10);
            fill_random(state->vector, 0x10);
            header->f8C = 1;
            header->left = header->size;
            header->f8 = 0;
            DNAS_END(func_L00_00561A48, 8, func_L00_0055CEC0);
        }
        if (state->filled > state->taken) {
            p = state->buffer + state->taken;
            result = state->taken;
            for (; result < state->filled; result++) {
                *to++ = *p++;
                left--;
                state->taken++;
                if (left == 0) {
                    return size;
                }
            }
            state->taken = 0;
            state->filled = 0;
        }
        if (header->started == 1 && header->left == 0 && state->filled == 0) {
            clear_bytes((u8 *)header, 4);
            if (++state->files < 6u) {
                continue;
            }
            return -100;
        }
        DNAS_BEGIN(func_L00_00561A48, 9, func_L00_0055CEC0);
        if (left < header->left) {
            result = func_L00_005633E0(to, left);
            if (left != result) {
                goto error;
            }
            to += result;
            header->left -= result;
            left = 0;
        } else {
            result = func_L00_005633E0(to, header->left);
            if (header->left != result) {
                goto error;
            }
            header->left = 0;
            left -= result;
            to += result;
            if ((result = state->read(tail, 0x80)) != 0x80) {
                goto error;
            }
            result = func_L00_0055BC50(tail, header->fC0, &word, plain);
            if (result != 0) {
                goto error;
            }
            if (func_0011A2DC(plain + 0x14, D_004B0FC0, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            func_L00_0055B718(state->hash, state->hashed, header->digest, header->total, 4);
            if (func_0011A2DC(header->digest, plain, 0x14) != 0) {
                result = -10202;
                goto error;
            }
            state->hashed = 0;
            if (state->seed_cipher != 0) {
                result = func_L00_0055C550(state->seed_cipher);
                if (result != 0) {
                    goto error;
                }
                state->seed_cipher = 0;
            }
            if (state->cipher != 0) {
                result = func_L00_0055C818(state->cipher);
                if (result != 0) {
                    goto error;
                }
                state->cipher = 0;
            }
            if ((result = state->read(state->buffer + state->filled, 0x80)) != 0x80) {
                goto error;
            }
            state->filled += 0x80;
        }
        DNAS_END(func_L00_00561A48, 9, func_L00_0055CEC0);
    }
    return size;
error:
    if (result == -1) {
        result = -100;
    }
    return result;
}
