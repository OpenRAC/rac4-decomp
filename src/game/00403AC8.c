/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"

typedef s32 (*Reader)(void *, s32);

typedef struct {
    u8 pad0[8];
    u32 f8; /* bytes read so far */
    u8 padC[0x80];
    u8 f8C;      /* the digest's flags */
    u8 f8D[0x17]; /* the digest */
    u32 fA4;     /* size of the protected data */
    u32 fA8;
    u8 padAC[0xC];
    u8 fB8;
    u8 padB9[2];
    u8 fBB; /* bytes to leave out of the first block */
    u8 fBC; /* blocks of the header still to read */
    u8 fBD; /* random blocks still to give out */
    u8 padBE;
    u8 fBF; /* bytes of padding read */
    u8 padC0[4];
    u8 fC4[0x40]; /* the label behind the data */
    u32 f104;     /* bytes in the label */
    u8 f108;      /* 0: data, 1: last block, 2: label, 3: done */
    u8 f109[0x43];
    u32 f14C;
    u8 pad150[4];
} Entry;

typedef struct {
    u8 pad0[0xFC];
    s32 fFC;
    Entry f100[10];
    u8 padE48[0x40];
    u8 fE88[0x10000]; /* the decrypted bytes */
    u32 f10E88;       /* the next one to give out */
    u32 f10E8C;       /* how many there are */
    u8 pad10E90[0x20];
    s32 f10EB0;
    u8 pad10EB4[0x20];
    s32 f10ED4;
    u8 f10ED8[0x10]; /* the encrypted block */
    u32 f10EE8;
    u8 f10EEC[0x10]; /* the block for the next cipher */
    u32 f10EFC;
    u8 f10F00[0x40]; /* the block for the digest */
    u32 f10F40;
    Reader f10F44;
} State;

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_003F9208(s32, s32, s32, u32);
extern s32 func_0011A2DC(const void *, const void *, u32);
extern s32 func_003F6188(void);
extern void func_003F7B38(u8 *, s32, u8 *, s32, s32);
extern s32 func_003F88D8(s32, u8 *, u8 *, s32);
extern s32 func_003F8B40(s32, u8 *, u8 *, s32);
extern State D_003B4A40;
extern u8 D_003CF858[];

static __inline__ u32 larger(u32 a, u32 b) {
    return a > b ? a : b;
}

#define RANDOM_BYTE() ((u32)((f32)func_003F6188() / 2147483647.0f * 256.0f))

#define NEXT_PAD() \
    if (entry->f14C < 0x10) { \
        byte[0] = entry->f109[entry->f14C++]; \
    } else { \
        byte[0] = RANDOM_BYTE(); \
    }

/* Reads size bytes of the current protected file into dst: decrypts it block by block, hashes the encrypted
 * bytes, replaces the label at the end and encrypts the blocks again with the other key. Returns the number of
 * bytes, or a negative error.
 * FAKEMATCH: the two ciphers and the digest are called through local pointers. The calls compile to plain jal, but
 * the pointers' address loads are in the first block when it is first scheduled and leave the code afterwards;
 * without them GCC puts the two halves of limit's constant and the copy of size too early. The disc shows that
 * at least three such addresses were there, not whose they were. */
s32 func_00403AC8(u8 *dst, s32 size) {
    State *state = &D_003B4A40;
    Entry *entry = &state->f100[state->fFC];
    s32 (*decrypt)(s32, u8 *, u8 *, s32) = func_003F8B40;
    s32 (*encrypt)(s32, u8 *, u8 *, s32) = func_003F88D8;
    void (*digest)(u8 *, s32, u8 *, s32, s32) = func_003F7B38;
    s32 left;
    u32 limit = 100000; /* the bytes of the data in its last block, once that is reached */
    u8 byte[1];
    u8 *src;
    u8 *out = dst;
    u8 *block;
    u32 i;
    u8 count;
    s32 result;

    left = size;
    while (left != 0) {
        if (state->f10E8C > state->f10E88) {
            src = &state->fE88[state->f10E88];
            for (i = state->f10E88; i < state->f10E8C; i++) {
                *out++ = *src++;
                left--;
                state->f10E88++;
                if (left == 0) {
                    goto done;
                }
            }
            state->f10E88 = 0;
            state->f10E8C = 0;
        }
        if (entry->fBC != 0) {
            count = entry->fBC;
            block = state->f10ED8;
            DNAS_BEGIN(func_00403AC8, 0, func_003F9208);
            if (count > 0) {
                result = state->f10F44(block, 0x10);
                if (result != 0x10) {
                    goto error;
                }
                for (i = 0; i < 0x10; i++) {
                    state->f10F00[state->f10F40++] = block[i];
                    if (state->f10F40 == 0x40) {
                        digest(state->f10F00, 0x40, entry->f8D, entry->fA4, entry->f8C);
                        entry->f8C = 2;
                        state->f10F40 = 0;
                    }
                }
                result = decrypt(state->f10EB0, block, block, 1);
                if (result != 0) {
                    goto error;
                }
                entry->fBC--;
                entry->f8 += 0x10;
            }
            DNAS_END(func_00403AC8, 0, func_003F9208);
        } else {
            if (entry->fBD != 0) {
                count = entry->fBD;
                if (count > 0) {
                    for (i = 0; i < 0x10; i++) {
                        state->f10EEC[i] = RANDOM_BYTE();
                    }
                    result = encrypt(state->f10ED4, state->f10EEC, &state->fE88[state->f10E8C], 1);
                    if (result != 0) {
                        goto error;
                    }
                    state->f10E8C += 0x10;
                    entry->fBD--;
                }
            } else {
                if (entry->f8 < entry->fA4) {
                    result = state->f10F44(byte, 1);
                    if (result != 1) {
                        goto error;
                    }
                    if (entry->f8 >= (entry->fB8 << 4) + entry->fA8 && entry->f108 == 0) {
                        entry->f108 = 1;
                        limit = state->f10EE8;
                    }
                    entry->f8++;
                    state->f10ED8[state->f10EE8++] = byte[0];
                    state->f10F00[state->f10F40++] = byte[0];
                    if (state->f10F40 == 0x40) {
                        digest(state->f10F00, 0x40, entry->f8D, entry->fA4, entry->f8C);
                        entry->f8C = 2;
                        state->f10F40 = 0;
                    }
                } else {
                    if (entry->fBF >= 0x11) {
                        result = -1;
                        goto error;
                    }
                    if (entry->f14C < 0x10) {
                        byte[0] = entry->f109[entry->f14C++];
                    } else {
                        byte[0] = RANDOM_BYTE();
                        entry->fBF++;
                    }
                    state->f10ED8[state->f10EE8++] = byte[0];
                }
                if (state->f10EE8 == 0x10) {
                    src = &state->fE88[state->f10E8C];
                    if (entry->f108 < 3) {
                        result = decrypt(state->f10EB0, state->f10ED8, state->f10ED8, 1);
                        if (result != 0) {
                            goto error;
                        }
                    }
                    state->f10EE8 = 0;
                    if (entry->fBB != 0) {
                        state->f10EE8 = entry->fBB;
                        entry->fBB = 0;
                    }
                    i = larger(entry->fBB, state->f10EFC);
                    for (; i < 0x10; i++) {
                        if (entry->f108 == 0) {
                            state->f10EEC[i] = state->f10ED8[state->f10EE8++];
                        } else if (entry->f108 == 1) {
                            if (state->f10EE8 < limit) {
                                state->f10EEC[state->f10EFC++] = state->f10ED8[state->f10EE8++];
                            } else {
                                NEXT_PAD();
                                state->f10EEC[state->f10EFC++] = byte[0];
                                entry->fC4[entry->f104++] = state->f10ED8[state->f10EE8++];
                            }
                        } else if (entry->f108 == 2) {
                            NEXT_PAD();
                            state->f10EEC[state->f10EFC++] = byte[0];
                            entry->fC4[entry->f104++] = state->f10ED8[state->f10EE8++];
                            if (entry->f104 == 0x10) {
                                DNAS_BEGIN(func_00403AC8, 1, func_003F9208);
                                if (func_0011A2DC(entry->fC4, D_003CF858, 0x10) != 0) {
                                    result = -10201;
                                    goto error;
                                }
                                entry->f108 = 3;
                                DNAS_END(func_00403AC8, 1, func_003F9208);
                            }
                        } else if (entry->f108 == 3) {
                            NEXT_PAD();
                            state->f10EEC[state->f10EFC++] = byte[0];
                        }
                    }
                    if (entry->f104 != 0 && entry->f108 == 1) {
                        entry->f108 = 2;
                    }
                    result = encrypt(state->f10ED4, state->f10EEC, src, 1);
                    if (result != 0) {
                        goto error;
                    }
                    state->f10E8C += 0x10;
                    state->f10EFC = 0;
                    for (i = state->f10EE8; i < 0x10; i++) {
                        if (entry->f108 == 0) {
                            state->f10EEC[state->f10EFC++] = state->f10ED8[state->f10EE8++];
                        } else if (entry->f108 == 1) {
                            if (state->f10EE8 < limit) {
                                state->f10EEC[state->f10EFC++] = state->f10ED8[state->f10EE8++];
                            } else {
                                NEXT_PAD();
                                state->f10EEC[state->f10EFC++] = byte[0];
                                entry->fC4[entry->f104++] = state->f10ED8[state->f10EE8++];
                            }
                        } else if (entry->f108 == 2) {
                            NEXT_PAD();
                            state->f10EEC[state->f10EFC++] = byte[0];
                            entry->fC4[entry->f104++] = state->f10ED8[state->f10EE8++];
                            DNAS_BEGIN(func_00403AC8, 2, func_003F9208);
                            if (entry->f104 == 0x10) {
                                if (func_0011A2DC(entry->fC4, D_003CF858, 0x10) != 0) {
                                    result = -10201;
                                    goto error;
                                }
                                entry->f108 = 3;
                            }
                            DNAS_END(func_00403AC8, 2, func_003F9208);
                        } else if (entry->f108 == 3) {
                            NEXT_PAD();
                            state->f10EEC[state->f10EFC++] = byte[0];
                        }
                    }
                    if (entry->f104 != 0 && entry->f108 == 1) {
                        entry->f108 = 2;
                    }
                    state->f10EE8 = 0;
                }
            }
        }
    }
    return size - left;
done:
    return size;
error:
    return result;
}
