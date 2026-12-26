/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef s32 (*Reader)(void *, s32);

typedef struct {
    u8 pad0[0x10F44];
    Reader read;
} State;

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp(s32, s32, s32, u32);
extern s32 libc_memcmp(const void *, const void *, u32);
extern s32 dnas_random_mp(void);
extern s32 dnas_seed_from_clock_mp(void);
extern s32 dnas_decrypt_with_record_mp(void *, u32, void *, void *);
extern s32 dnas_decrypt_buffer_mp(void *, u32, void *, void *);
extern State dnas_file_state;
extern u8 dnas_header_key_block_label[];
extern u8 dnas_header_length_block_label[];
extern u8 dnas_header_size_block_label[];
extern u8 dnas_header_data_block_label[];

/* Overwrite size bytes at p with random ones. */
static __inline__ void fill_random(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = (u32)((f32)dnas_random_mp() / 2147483647.0f * 256.0f);
    }
}

static __inline__ void fill_random_int(u8 *p, s32 size) {
    s32 i;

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

static __inline__ void clear_bytes(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = 0;
    }
}

/* Clears the library's state, reads the 0x580 bytes of the protected header through read, decrypts its parts one
 * after the other, checks the label behind each of them and writes the size of the whole file to *total. Every
 * buffer is overwritten with random bytes after its use. Returns 0, or a negative error. */
s32 dnas_read_file_length_mp(void *unused_0, void *unused_1, void *unused_2, s32 *total, Reader read) {
    u8 data[0x580];
    u8 scratch[0x80];
    u8 plain[0x80];
    u8 key[0x20];
    u32 word;
    u32 length;
    u32 count;
    s32 result;
    u32 first;
    u32 second;
    s32 size;
    u32 n;
    s32 (*verify)(void *, u32, void *, void *) = dnas_decrypt_with_record_mp;
    s32 (*decrypt)(void *, u32, void *, void *) = dnas_decrypt_buffer_mp;
    State *state = &dnas_file_state;

    for (n = 0; n < sizeof(State); n++) {
        ((u8 *)state)[n] = 0;
    }
    dnas_seed_from_clock_mp();
    state->read = read;
    result = read(data, 0x580);
    if (result != 0x580) {
        goto error;
    }
    DNAS_BEGIN(func_L00_00560B50, 0, func_L00_0055C9C0);
    result = verify(data + 0x300, 0x53, &word, plain);
    if (result != 0) {
        goto error;
    }
    if (libc_memcmp(plain + 0x20, dnas_header_key_block_label, 0x10) != 0) {
        result = -10201;
        goto error;
    }
    copy_bytes(key, plain, 0x20);
    fill_random(plain, 0x80);
    result = decrypt(key, 0x80, data + 0x500, plain);
    if (result != 0) {
        goto error;
    }
    clear_bytes(key, 0x20);
    if (libc_memcmp(plain + 0xA, dnas_header_length_block_label, 0x10) != 0) {
        result = -10201;
        goto error;
    }
    first = plain[5];
    second = plain[4];
    DNAS_END(func_L00_00560B50, 0, func_L00_0055C9C0);
    fill_random(plain, 0x80);
    DNAS_BEGIN(func_L00_00560B50, 1, func_L00_0055C9C0);
    result = verify(data + 0x280, second, &word, plain);
    if (result != 0) {
        goto error;
    }
    if (libc_memcmp(plain + 0xB, dnas_header_size_block_label, 0x10) != 0) {
        result = -10201;
        goto error;
    }
    copy_bytes((u8 *)&length, plain, 4);
    count = plain[0xA];
    clear_bytes(plain, 0x80);
    size = length + count * 0x10 + 0x10;
    word = 0x10 - (size & 0xF);
    if (word == 0x10) {
        word = 0;
    }
    size += word;
    length = 0;
    fill_random((u8 *)&count, 4);
    fill_random((u8 *)&word, 4);
    fill_random((u8 *)&length, 4);
    *total = size;
    result = verify(data, first, &word, plain);
    if (result != 0) {
        goto error;
    }
    DNAS_END(func_L00_00560B50, 1, func_L00_0055C9C0);
    if (libc_memcmp(plain + 4, dnas_header_data_block_label, 0x10) != 0) {
        result = -10201;
        goto error;
    }
    copy_bytes((u8 *)&word, plain, 4);
    fill_random(plain, 0x80);
    *total += 0x600;
    DNAS_BEGIN(func_L00_00560B50, 2, func_L00_0055C9C0);
    if (word != 0x20005) {
        clear_bytes((u8 *)&word, 4);
        goto error;
    }
    clear_bytes((u8 *)&word, 4);
    DNAS_END(func_L00_00560B50, 2, func_L00_0055C9C0);
    return result;
error:
    DNAS_BEGIN(func_L00_00560B50, 3, func_L00_0055C9C0);
    fill_random_int(plain, 0x80);
    fill_random_int(scratch, 0x80);
    if (result == -1) {
        result = -100;
    }
    DNAS_END(func_L00_00560B50, 3, func_L00_0055C9C0);
    return result;
}
