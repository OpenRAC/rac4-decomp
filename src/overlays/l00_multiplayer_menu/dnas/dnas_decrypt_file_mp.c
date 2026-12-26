/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef s32 (*Reader)(void *, s32);

typedef struct {
    u8 header_read; /* 1 once the header has been read */
    u8 pad1[3];
    u32 bytes_left; /* bytes of the contents still to read */
    u32 bytes_read; /* bytes read so far */
    u8 fC[0x80];    /* the file's key and its first block */
    u8 f8C;         /* the digest's flags */
    u8 f8D[0x17];   /* the digest */
    u32 fA4;        /* size of the protected data */
    u32 fA8;
    u8 padAC[8];
    u32 fB4; /* size of the contents */
    u8 fB8;
    u8 fB9;
    u8 fBA;
    u8 fBB;
    u8 fBC; /* blocks of the header still to read */
    u8 fBD; /* random blocks still to give out */
    u8 fBE; /* bytes of padding */
    u8 fBF;
    u32 fC0;
    u8 fC4[0x40];
    u32 f104;
    u8 f108;
    u8 f109[0x43];
    u32 f14C;
    u8 pad150[4];
} DnasFileState;

typedef struct {
    u8 pad0[0xFC];
    u32 fFC;
    DnasFileState f100[10];
    u8 padE48[0x40];
    u8 pending[0x10000]; /* the bytes to give out */
    u32 pending_pos;     /* the next one */
    u32 pending_count;   /* how many there are */
    u8 f10E90[0x10];
    u8 f10EA0[0x10];
    s32 f10EB0;
    u8 f10EB4[0x10];
    u8 f10EC4[0x10];
    s32 f10ED4;
    u8 pad10ED8[0x28];
    u8 f10F00[0x40]; /* the block for the digest */
    u32 f10F40;
    Reader read;
} State;

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp(s32, s32, s32, u32);
extern s32 libc_memcmp(const void *, const void *, u32);
extern s32 dnas_derive_device_key(u8 *);
extern void dnas_sha1_update(u8 *, s32, u8 *, s32, s32);
extern s32 func_003F8070(void *, u32, void *, void *);
extern s32 dnas_read_protected_file(u8 *, s32);
extern s32 dnas_random_mp(void);
extern s32 dnas_init_rc6_encrypt_key16_mp(void *, void *, s32 *);
extern s32 dnas_rc6_encrypt_finish_mp(s32);
extern s32 dnas_init_rc6_decrypt_key16_mp(void *, void *, s32 *);
extern s32 func_L00_0055C318(s32);
extern s32 dnas_encrypt_buffer_mp(void *, u32, void *, void *);
extern s32 dnas_decrypt_buffer_mp(void *, u32, void *, void *);
extern State dnas_file_state;
extern u8 dnas_header_key_block_label[];
extern u8 dnas_header_length_block_label[];
extern u8 dnas_header_size_block_label[];
extern u8 dnas_header_data_block_label[];
extern u8 dnas_file_entry_label[];
extern u8 dnas_file_request_block_label[];
extern u8 dnas_file_reply_block_label[];
extern u8 dnas_file_data_block_label[];

/* Overwrite size bytes at p with random ones. */
static __inline__ void fill_random(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = (u32)((f32)dnas_random_mp() / 2147483647.0f * 256.0f);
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

/* Reads size bytes of the current protected file into dst. The first call for a file reads and decrypts the record in
 * front of it, checks its labels, sets up the two ciphers and leaves a record of its own in the state's buffer, which
 * is given out first. After the last byte of the contents the digest is checked and the ciphers are closed. Returns
 * size, or a negative error. */
s32 dnas_decrypt_file_mp(u8 *out, s32 size) {
    u8 record[0x80];
    u8 plain[0x80];
    u8 saved[0x80];
    u8 key[0x20];
    u8 pair[0x20];
    u8 file_key[0x20];
    u32 word;
    u32 first_size;
    u32 second_size;
    u32 key_size;
    s32 result;
    u32 version_size;
    u32 left;
    u32 i;
    u32 pad;
    u32 total;
    u32 length;
    s32 count;
    u8 *p;
    u8 *source;
    u8 *label;
    u8 *dst;
    u8 *head;
    State *state = &dnas_file_state;
    s32 (*decrypt)(void *, u32, void *, void *) = dnas_decrypt_buffer_mp;
    s32 (*verify)(void *, u32, void *, void *) = func_003F8070;
    DnasFileState *entry;

    left = size;
    dst = out;
    while (left != 0) {
        entry = &state->f100[0];
        DNAS_BEGIN(func_L00_00561548, 0, func_L00_0055C9C0);
        source = dnas_file_entry_label;
        copy_bytes(entry->f109, source, 0x10);
        DNAS_END(func_L00_00561548, 0, func_L00_0055C9C0);
        if (entry->header_read == 0) {
            DNAS_BEGIN(func_L00_00561548, 1, func_L00_0055C9C0);
            entry->header_read = 1;
            p = &state->pending[state->pending_count];
            count = result = state->read(p, 0x80);
            if (count != 0x80) {
                goto error;
            }
            p += 0x80;
            state->pending_count += 0x80;
            count = result = state->read(p, 0x80);
            if (count != 0x80) {
                goto error;
            }
            p += 0x80;
            state->pending_count += 0x80;
            count = result = state->read(saved, 0x80);
            if (count != 0x80) {
                goto error;
            }
            count = result = state->read(p, 0x80);
            if (count != 0x80) {
                goto error;
            }
            p += 0x80;
            state->pending_count += 0x80;
            for (i = 0; i < 0x20; i++) {
                pair[i] = (u32)((f32)dnas_random_mp() / 2147483647.0f * 256.0f);
            }
            DNAS_END(func_L00_00561548, 1, func_L00_0055C9C0);
            DNAS_BEGIN(func_L00_00561548, 2, func_L00_0055C9C0);
            result = dnas_derive_device_key(key);
            if (result != 0) {
                goto error;
            }
            copy_bytes(plain, pair, 0x20);
            label = plain + 0x20;
            source = dnas_file_request_block_label;
            copy_bytes(label, source, 0x10);
            result = dnas_encrypt_buffer_mp(key, 0x80, plain, p);
            if (result != 0) {
                goto error;
            }
            p += 0x80;
            state->pending_count += 0x80;
            fill_random(key, 0x20);
            DNAS_END(func_L00_00561548, 2, func_L00_0055C9C0);
            DNAS_BEGIN(func_L00_00561548, 3, func_L00_0055C9C0);
            copy_bytes(state->f10EB4, pair, 0x10);
            copy_bytes(state->f10EC4, pair + 0x10, 0x10);
            result = dnas_init_rc6_encrypt_key16_mp(state->f10EB4, state->f10EC4, &state->f10ED4);
            if (result != 0) {
                goto error;
            }
            fill_random(pair, 0x20);
            count = result = state->read(p, 0x80);
            if (count != 0x80) {
                goto error;
            }
            p += 0x80;
            state->pending_count += 0x80;
            count = result = state->read(p, 0x80);
            if (count != 0x80) {
                goto error;
            }
            p += 0x80;
            state->pending_count += 0x80;
            count = result = state->read(p, 0x80);
            if (count != 0x80) {
                goto error;
            }
            first_size = 0x53;
            result = verify(p, first_size, &word, plain);
            if (result != 0) {
                goto error;
            }
            fill_random((u8 *)&first_size, 4);
            if (libc_memcmp(label, dnas_header_key_block_label, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            copy_bytes(file_key, plain, 0x20);
            fill_random(plain, 0x80);
            p += 0x80;
            state->pending_count += 0x80;
            count = result = state->read(p, 0x200);
            if (count != 0x200) {
                goto error;
            }
            p += 0x200;
            state->pending_count += 0x200;
            DNAS_END(func_L00_00561548, 3, func_L00_0055C9C0);
            DNAS_BEGIN(func_L00_00561548, 4, func_L00_0055C9C0);
            result = decrypt(file_key, 0x80, p - 0x80, plain);
            if (result != 0) {
                goto error;
            }
            clear_bytes(file_key, 0x20);
            if (libc_memcmp(plain + 0xA, dnas_header_length_block_label, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            key_size = plain[0];
            second_size = plain[4];
            entry->fC0 = plain[2];
            version_size = plain[5];
            fill_random(plain, 0x80);
            DNAS_END(func_L00_00561548, 4, func_L00_0055C9C0);
            DNAS_BEGIN(func_L00_00561548, 5, func_L00_0055C9C0);
            result = verify(p - 0x580, version_size, &word, plain);
            if (result != 0) {
                goto error;
            }
            if (libc_memcmp(plain + 4, dnas_header_data_block_label, 0x10) != 0) {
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
            result = verify(p - 0x300, second_size, &word, plain);
            if (result != 0) {
                goto error;
            }
            fill_random((u8 *)&second_size, 4);
            if (libc_memcmp(plain + 0xB, dnas_header_size_block_label, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            head = plain;
            copy_bytes((u8 *)&entry->fA8, head, 4);
            label = head + 8;
            DNAS_END(func_L00_00561548, 5, func_L00_0055C9C0);
            DNAS_BEGIN(func_L00_00561548, 6, func_L00_0055C9C0);
            entry->fBC = entry->fB8 = *label;
            entry->fB9 = head[9];
            entry->fBD = entry->fBA = head[0xA];
            total = entry->fB8 * 0x10 + entry->fA8 + 0x10;
            pad = 0x10 - (total & 0xF);
            if (pad == 0x10) {
                pad = 0;
            }
            entry->fA4 = total + pad;
            DNAS_END(func_L00_00561548, 6, func_L00_0055C9C0);
            DNAS_BEGIN(func_L00_00561548, 7, func_L00_0055C9C0);
            length = entry->fA8 + entry->fBA * 0x10 + 0x10;
            pad = 0x10 - (length & 0xF);
            if (pad == 0x10) {
                pad = 0;
            }
            entry->fB4 = length + pad;
            fill_random(plain, 0x80);
            entry->fBE = pad;
            result = verify(saved, key_size, &word, plain);
            if (result != 0) {
                goto error;
            }
            fill_random((u8 *)&key_size, 4);
            fill_random(saved, 0x80);
            label = plain + 0x20;
            if (libc_memcmp(label, dnas_file_reply_block_label, 0x10) != 0) {
                result = -10201;
                goto error;
            }
            copy_bytes(entry->fC, plain, 0x20);
            DNAS_END(func_L00_00561548, 7, func_L00_0055C9C0);
            DNAS_BEGIN(func_L00_00561548, 8, func_L00_0055C9C0);
            copy_bytes_int(state->f10E90, entry->fC, 0x10);
            copy_bytes_int(state->f10EA0, entry->fC + 0x10, 0x10);
            fill_random(plain, 0x80);
            fill_random(saved, 0x80);
            fill_random(entry->fC, 0x20);
            result = dnas_init_rc6_decrypt_key16_mp(state->f10E90, state->f10EA0, &state->f10EB0);
            if (result != 0) {
                goto error;
            }
            fill_random(state->f10E90, 0x10);
            fill_random(state->f10EA0, 0x10);
            entry->bytes_left = entry->fB4;
            entry->f8C = 1;
            entry->bytes_read = 0;
            DNAS_END(func_L00_00561548, 8, func_L00_0055C9C0);
        }
        if (state->pending_count > state->pending_pos) {
            p = &state->pending[state->pending_pos];
            for (i = state->pending_pos; i < state->pending_count; i++) {
                *dst++ = *p++;
                left--;
                state->pending_pos++;
                if (left == 0) {
                    goto done;
                }
            }
            state->pending_pos = 0;
            state->pending_count = 0;
        }
        if (entry->header_read == 1 && entry->bytes_left == 0 && state->pending_count == 0) {
            clear_bytes((u8 *)entry, 4);
            state->fFC++;
            if (state->fFC >= 6) {
                return -100;
            }
        } else {
            DNAS_BEGIN(func_L00_00561548, 9, func_L00_0055C9C0);
            if (left < entry->bytes_left) {
                result = dnas_read_protected_file(dst, left);
                if (left != result) {
                    goto error;
                }
                dst += result;
                entry->bytes_left -= result;
                left = 0;
            } else {
                result = dnas_read_protected_file(dst, entry->bytes_left);
                if (entry->bytes_left != result) {
                    goto error;
                }
                dst += result;
                left -= result;
                entry->bytes_left = 0;
                count = result = state->read(record, 0x80);
                if (count != 0x80) {
                    goto error;
                }
                result = verify(record, entry->fC0, &word, plain);
                if (result != 0) {
                    goto error;
                }
                if (libc_memcmp(plain + 0x14, dnas_file_data_block_label, 0x10) != 0) {
                    result = -10201;
                    goto error;
                }
                dnas_sha1_update(state->f10F00, state->f10F40, entry->f8D, entry->fA4, 4);
                if (libc_memcmp(entry->f8D, plain, 0x14) != 0) {
                    result = -10202;
                    goto error;
                }
                state->f10F40 = 0;
                if (state->f10ED4 != 0) {
                    result = dnas_rc6_encrypt_finish_mp(state->f10ED4);
                    if (result != 0) {
                        goto error;
                    }
                    state->f10ED4 = 0;
                }
                if (state->f10EB0 != 0) {
                    result = func_L00_0055C318(state->f10EB0);
                    if (result != 0) {
                        goto error;
                    }
                    state->f10EB0 = 0;
                }
                count = result = state->read(&state->pending[state->pending_count], 0x80);
                if (count != 0x80) {
                    goto error;
                }
                state->pending_count += 0x80;
            }
            DNAS_END(func_L00_00561548, 9, func_L00_0055C9C0);
        }
    }
done:
    return size;
error:
    if (result == -1) {
        result = -100;
    }
    return result;
}
