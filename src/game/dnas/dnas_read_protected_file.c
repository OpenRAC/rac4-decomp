/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef s32 (*Reader)(void *, s32);

typedef struct {
    u8 pad0[8];
    u32 bytes_read; /* bytes read so far */
    u8 padC[0x80];
    u8 f8C;      /* the digest's flags */
    u8 f8D[0x17]; /* the digest */
    u32 fA4;     /* size of the protected data */
    u32 fA8;
    u8 padAC[0xC];
    u8 fB8;
    u8 padB9[2];
    u8 skip_bytes;         /* bytes to leave out of the first block */
    u8 header_blocks_left; /* blocks of the header still to read */
    u8 random_blocks_left; /* random blocks still to give out */
    u8 padBE;
    u8 padding_read; /* bytes of padding read */
    u8 padC0[4];
    u8 fC4[0x40];     /* the label behind the data */
    u32 label_length; /* bytes in the label */
    u8 phase;         /* 0: data, 1: last block, 2: label, 3: done */
    u8 f109[0x43];
    u32 f14C;
    u8 pad150[4];
} Entry;

typedef struct {
    u8 pad0[0xFC];
    s32 current_entry;
    Entry entries[10];
    u8 padE48[0x40];
    u8 plain_bytes[0x10000]; /* the decrypted bytes */
    u32 plain_position;      /* the next one to give out */
    u32 plain_length;        /* how many there are */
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
extern void dnas_block_driver(s32, s32, s32, u32);
extern s32 libc_memcmp(const void *, const void *, u32);
extern s32 dnas_random(void);
extern void dnas_sha1_update(u8 *, s32, u8 *, s32, s32);
extern s32 dnas_cipher_encrypt_blocks(s32, u8 *, u8 *, s32);
extern s32 dnas_decrypt_blocks(s32, u8 *, u8 *, s32);
extern State dnas_file_state;
extern u8 dnas_protected_file_label[];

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
s32 dnas_read_protected_file(u8 *destination, s32 size) {
    State *state = &dnas_file_state;
    Entry *entry = &state->entries[state->current_entry];
    s32 (*decrypt)(s32, u8 *, u8 *, s32) = dnas_decrypt_blocks;
    s32 (*encrypt)(s32, u8 *, u8 *, s32) = dnas_cipher_encrypt_blocks;
    void (*digest)(u8 *, s32, u8 *, s32, s32) = dnas_sha1_update;
    s32 bytes_left;
    u32 limit = 100000; /* the bytes of the data in its last block, once that is reached */
    u8 byte[1];
    u8 *source;
    u8 *output = destination;
    u8 *block;
    u32 i;
    u8 count;
    s32 result;

    bytes_left = size;
    while (bytes_left != 0) {
        if (state->plain_length > state->plain_position) {
            source = &state->plain_bytes[state->plain_position];
            for (i = state->plain_position; i < state->plain_length; i++) {
                *output++ = *source++;
                bytes_left--;
                state->plain_position++;
                if (bytes_left == 0) {
                    goto done;
                }
            }
            state->plain_position = 0;
            state->plain_length = 0;
        }
        if (entry->header_blocks_left != 0) {
            count = entry->header_blocks_left;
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
                entry->header_blocks_left--;
                entry->bytes_read += 0x10;
            }
            DNAS_END(func_00403AC8, 0, func_003F9208);
        } else {
            if (entry->random_blocks_left != 0) {
                count = entry->random_blocks_left;
                if (count > 0) {
                    for (i = 0; i < 0x10; i++) {
                        state->f10EEC[i] = RANDOM_BYTE();
                    }
                    result = encrypt(state->f10ED4, state->f10EEC, &state->plain_bytes[state->plain_length], 1);
                    if (result != 0) {
                        goto error;
                    }
                    state->plain_length += 0x10;
                    entry->random_blocks_left--;
                }
            } else {
                if (entry->bytes_read < entry->fA4) {
                    result = state->f10F44(byte, 1);
                    if (result != 1) {
                        goto error;
                    }
                    if (entry->bytes_read >= (entry->fB8 << 4) + entry->fA8 && entry->phase == 0) {
                        entry->phase = 1;
                        limit = state->f10EE8;
                    }
                    entry->bytes_read++;
                    state->f10ED8[state->f10EE8++] = byte[0];
                    state->f10F00[state->f10F40++] = byte[0];
                    if (state->f10F40 == 0x40) {
                        digest(state->f10F00, 0x40, entry->f8D, entry->fA4, entry->f8C);
                        entry->f8C = 2;
                        state->f10F40 = 0;
                    }
                } else {
                    if (entry->padding_read >= 0x11) {
                        result = -1;
                        goto error;
                    }
                    if (entry->f14C < 0x10) {
                        byte[0] = entry->f109[entry->f14C++];
                    } else {
                        byte[0] = RANDOM_BYTE();
                        entry->padding_read++;
                    }
                    state->f10ED8[state->f10EE8++] = byte[0];
                }
                if (state->f10EE8 == 0x10) {
                    source = &state->plain_bytes[state->plain_length];
                    if (entry->phase < 3) {
                        result = decrypt(state->f10EB0, state->f10ED8, state->f10ED8, 1);
                        if (result != 0) {
                            goto error;
                        }
                    }
                    state->f10EE8 = 0;
                    if (entry->skip_bytes != 0) {
                        state->f10EE8 = entry->skip_bytes;
                        entry->skip_bytes = 0;
                    }
                    i = larger(entry->skip_bytes, state->f10EFC);
                    for (; i < 0x10; i++) {
                        if (entry->phase == 0) {
                            state->f10EEC[i] = state->f10ED8[state->f10EE8++];
                        } else if (entry->phase == 1) {
                            if (state->f10EE8 < limit) {
                                state->f10EEC[state->f10EFC++] = state->f10ED8[state->f10EE8++];
                            } else {
                                NEXT_PAD();
                                state->f10EEC[state->f10EFC++] = byte[0];
                                entry->fC4[entry->label_length++] = state->f10ED8[state->f10EE8++];
                            }
                        } else if (entry->phase == 2) {
                            NEXT_PAD();
                            state->f10EEC[state->f10EFC++] = byte[0];
                            entry->fC4[entry->label_length++] = state->f10ED8[state->f10EE8++];
                            if (entry->label_length == 0x10) {
                                DNAS_BEGIN(func_00403AC8, 1, func_003F9208);
                                if (libc_memcmp(entry->fC4, dnas_protected_file_label, 0x10) != 0) {
                                    result = -10201;
                                    goto error;
                                }
                                entry->phase = 3;
                                DNAS_END(func_00403AC8, 1, func_003F9208);
                            }
                        } else if (entry->phase == 3) {
                            NEXT_PAD();
                            state->f10EEC[state->f10EFC++] = byte[0];
                        }
                    }
                    if (entry->label_length != 0 && entry->phase == 1) {
                        entry->phase = 2;
                    }
                    result = encrypt(state->f10ED4, state->f10EEC, source, 1);
                    if (result != 0) {
                        goto error;
                    }
                    state->plain_length += 0x10;
                    state->f10EFC = 0;
                    for (i = state->f10EE8; i < 0x10; i++) {
                        if (entry->phase == 0) {
                            state->f10EEC[state->f10EFC++] = state->f10ED8[state->f10EE8++];
                        } else if (entry->phase == 1) {
                            if (state->f10EE8 < limit) {
                                state->f10EEC[state->f10EFC++] = state->f10ED8[state->f10EE8++];
                            } else {
                                NEXT_PAD();
                                state->f10EEC[state->f10EFC++] = byte[0];
                                entry->fC4[entry->label_length++] = state->f10ED8[state->f10EE8++];
                            }
                        } else if (entry->phase == 2) {
                            NEXT_PAD();
                            state->f10EEC[state->f10EFC++] = byte[0];
                            entry->fC4[entry->label_length++] = state->f10ED8[state->f10EE8++];
                            DNAS_BEGIN(func_00403AC8, 2, func_003F9208);
                            if (entry->label_length == 0x10) {
                                if (libc_memcmp(entry->fC4, dnas_protected_file_label, 0x10) != 0) {
                                    result = -10201;
                                    goto error;
                                }
                                entry->phase = 3;
                            }
                            DNAS_END(func_00403AC8, 2, func_003F9208);
                        } else if (entry->phase == 3) {
                            NEXT_PAD();
                            state->f10EEC[state->f10EFC++] = byte[0];
                        }
                    }
                    if (entry->label_length != 0 && entry->phase == 1) {
                        entry->phase = 2;
                    }
                    state->f10EE8 = 0;
                }
            }
        }
    }
    return size - bytes_left;
done:
    return size;
error:
    return result;
}
