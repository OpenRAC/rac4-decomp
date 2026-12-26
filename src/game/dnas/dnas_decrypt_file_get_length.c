/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver(s32, s32, s32, u32);
extern s32 libc_memcmp(const void *, const void *, u32);
extern s32 dnas_random(void);
extern s32 dnas_seed_from_clock(void);
extern s32 dnas_random_word(u32 *);
extern s32 func_003F8070(void *, u32, void *, void *);
extern s32 dnas_decrypt_buffer(void *, u32, void *, void *);
extern u8 dnas_file_key_label[];
extern u8 dnas_file_layout_label[];
extern u8 dnas_file_version_label[];
extern u8 dnas_file_length_label[];

/* Overwrite size bytes at p with random ones. */
static __inline__ void fill_random(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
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

/* Decrypts the parts of a protected record one after the other, checks the label behind each of them and
 * writes the record's length to *length_out. Every buffer is overwritten with random bytes after its use.
 * Returns 0, or a negative error. */
s32 dnas_decrypt_file_get_length(s32 size, u8 *record, u32 *length_out) {
    u8 state[0x80];
    u8 key[0x20];
    u8 plain[0x80];
    u32 word;
    u32 word1;
    u32 word2;
    s32 result;
    u32 version_size;
    u32 header_size;
    u32 i;
    u8 *label;
    s32 (*verify)(void *, u32, void *, void *) = func_003F8070;
    s32 (*decrypt)(void *, u32, void *, void *) = dnas_decrypt_buffer;

    dnas_seed_from_clock();
    DNAS_BEGIN(func_003F1038, 0, func_003F9208);
    result = verify(record + 0x300, 0x53, &word, plain);
    if (result != 0) {
        goto end;
    }
    label = plain + 0x20;
    if (libc_memcmp(label, dnas_file_key_label, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes(key, plain, 0x20);
    fill_random(plain, 0x80);
    DNAS_END(func_003F1038, 0, func_003F9208);
    DNAS_BEGIN(func_003F1038, 1, func_003F9208);
    result = decrypt(key, 0x80, record + 0x500, plain);
    if (result != 0) {
        goto end;
    }
    clear_bytes(key, 0x20);
    label = plain + 0xA;
    if (libc_memcmp(label, dnas_file_layout_label, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    version_size = plain[5];
    header_size = plain[4];
    fill_random(plain, 0x80);
    result = verify(record, version_size, &word, plain);
    if (result != 0) {
        goto end;
    }
    DNAS_END(func_003F1038, 1, func_003F9208);
    DNAS_BEGIN(func_003F1038, 2, func_003F9208);
    label = plain + 4;
    if (libc_memcmp(label, dnas_file_version_label, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes((u8 *)&word, plain, 4);
    fill_random(plain, 0x80);
    if (word != 0x20005) {
        clear_bytes((u8 *)&word, 4);
        goto end;
    }
    clear_bytes((u8 *)&word, 4);
    result = verify(record + 0x280, header_size, &word, plain);
    if (result != 0) {
        goto end;
    }
    label = plain + 0xB;
    if (libc_memcmp(label, dnas_file_length_label, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes((u8 *)&word, plain + 4, 4);
    *length_out = word;
    fill_random((u8 *)&word1, 4);
    fill_random((u8 *)&word, 4);
    fill_random((u8 *)&word2, 4);
    DNAS_END(func_003F1038, 2, func_003F9208);
    result = 0;
end:
    DNAS_BEGIN(func_003F1038, 3, func_003F9208);
    /* FAKEMATCH: the store leaves no code. With it the address plain + 4 is needed on the error paths too, so gcse
     * gives it a register of its own that is set twice; the disc makes the address in $v0 and copies it to $s5. */
    label = plain + 4;
    for (i = 0; i < 0x80; i++) {
        state[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
    }
    fill_random(key, 0x20);
    dnas_random_word(&word);
    dnas_random_word(&word);
    dnas_random_word(&word);
    DNAS_END(func_003F1038, 3, func_003F9208);
    return result;
}
