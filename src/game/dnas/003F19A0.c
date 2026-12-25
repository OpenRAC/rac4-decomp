/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/game.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver(s32, s32, s32, u32);
extern s32 func_0011A2DC(const void *, const void *, u32);
extern void *func_0011A41C(void *, const void *, u32);
extern s32 func_003F4520(u8 *);
extern s32 dnas_random(void);
extern s32 dnas_seed_from_clock(void);
extern s32 dnas_random_word(u32 *);
extern void func_003F7890(u8 *, s32, u8 *);
extern s32 func_003F8070(void *, u32, void *, void *);
extern s32 dnas_cipher_encrypt_in_place(void *, void *, void *, s32);
extern s32 dnas_decrypt_buffer(void *, u32, void *, void *);
extern u8 D_003CF1D0[];
extern u8 D_003CF1E8[];
extern u8 D_003CF200[];
extern u8 D_003CF218[];
extern u8 D_003CF230[];
extern u8 D_003CF248[];
extern u8 D_003CF260[];
extern u8 D_003CF278[];
extern u8 D_003CF290[];
extern u8 D_003CF2A8[];
extern u8 D_003CF2C0[];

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

/* Decrypts a protected file and copies size bytes of its contents to out. The parts of the record in front of the
 * file are decrypted one after the other, and the label behind each of them is checked; they hold the keys, the
 * file's length and its digest. Every buffer is overwritten with random bytes after its use. Returns 0, or a
 * negative error. */
s32 func_003F19A0(void *arg0, u8 *record, u32 size, void *out) {
    u8 digest[0x14];
    u8 scratch[0x80];
    u8 header[0x80];
    u8 first[0x80];
    u8 pair[0x80];
    u8 plain[0x80];
    u8 file_key[0x20];
    u8 key[0x20];
    u8 body_key[0x20];
    u8 own_key[0x20];
    u32 word;
    u32 header_size;
    s32 length;
    u32 left_size;
    u32 right_size;
    u32 digest_size;
    u32 key_size;
    s32 pad;
    s32 blocks;
    u32 first_size;
    s32 result;
    u32 version_size;
    s32 offset;
    s32 total;
    u32 i;
    u8 *from;
    u8 *to;
    s32 (*verify)(void *, u32, void *, void *) = func_003F8070;
    s32 (*decrypt)(void *, u32, void *, void *) = dnas_decrypt_buffer;
    s32 (*make_key)(u8 *) = func_003F4520;

    blocks = 0;
    DNAS_BEGIN(func_003F19A0, 0, func_003F9208);
    dnas_seed_from_clock();
    first_size = 0x53;
    result = verify(record + 0x300, first_size, &word, first);
    if (result != 0) {
        goto end;
    }
    if (func_0011A2DC(first + 0x20, D_003CF1D0, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes(key, first, 0x20);
    fill_random(first, 0x80);
    first_size = 0xB;
    DNAS_END(func_003F19A0, 0, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 1, func_003F9208);
    result = decrypt(key, 0x80, record + 0x500, plain);
    if (result != 0) {
        goto end;
    }
    if (func_0011A2DC(plain + 0xA, D_003CF1E8, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    clear_bytes(key, 0x20);
    key_size = plain[1];
    digest_size = plain[3];
    header_size = plain[4];
    version_size = plain[5];
    left_size = plain[7];
    right_size = plain[8];
    fill_random(first, 0x80);
    DNAS_END(func_003F19A0, 1, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 2, func_003F9208);
    result = make_key(own_key);
    if (result != 0) {
        goto end;
    }
    result = decrypt(own_key, 0x80, record + 0x180, plain);
    if (result != 0) {
        goto end;
    }
    fill_random(own_key, 0x20);
    from = plain + 0x20;
    if (func_0011A2DC(from, D_003CF230, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes(body_key, plain, 0x20);
    clear_bytes(plain, 0x80);
    DNAS_END(func_003F19A0, 2, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 3, func_003F9208);
    result = verify(record, version_size, &word, plain);
    if (result != 0) {
        goto end;
    }
    if (func_0011A2DC(plain + 4, D_003CF200, 0x10) != 0) {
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
    fill_random((u8 *)&header_size, 4);
    if (func_0011A2DC(plain + 0xB, D_003CF218, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes(header, plain, 0x80);
    fill_random(plain, 0x80);
    blocks = header[0xA];
    DNAS_END(func_003F19A0, 3, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 4, func_003F9208);
    copy_bytes((u8 *)&length, header, 4);
    pad = 0x10 - (length & 0xF);
    offset = blocks * 0x10;
    if (pad == 0x10) {
        pad = 0;
    }
    total = offset + pad + length + 0x10;
    to = record + 0x580;
    DNAS_END(func_003F19A0, 4, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 5, func_003F9208);
    result = decrypt(body_key, total, to, to);
    if (result != 0) {
        goto end;
    }
    pad = header[0xA] * 0x10 + length;
    if (func_0011A2DC(to + header[0xA] * 0x10 + length, D_003CF248, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    fill_random(body_key, 0x20);
    result = verify(record + 0x380, left_size, &word, plain);
    if (result != 0) {
        goto end;
    }
    from = plain + 0x40;
    if (func_0011A2DC(from, D_003CF260, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes_int(pair, plain, 0x40);
    fill_random((u8 *)&left_size, 4);
    fill_random(plain, 0x80);
    from = plain + 0x40;
    result = verify(record + 0x480, right_size, &word, plain);
    if (result != 0) {
        goto end;
    }
    if (func_0011A2DC(from, D_003CF278, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes_int(pair + 0x40, plain, 0x40);
    fill_random((u8 *)&right_size, 4);
    fill_random(plain, 0x80);
    from = record + header[0xA] * 0x10 + 0x580;
    DNAS_END(func_003F19A0, 5, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 6, func_003F9208);
    func_003F7890(from, length, digest);
    result = verify(record + total + 0x580, digest_size, &word, plain);
    if (result != 0) {
        goto end;
    }
    fill_random((u8 *)&digest_size, 4);
    if (func_0011A2DC(plain + 0x14, D_003CF290, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    DNAS_END(func_003F19A0, 6, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 7, func_003F9208);
    if (func_0011A2DC(digest, plain, 0x14) != 0) {
        result = -10202;
        goto end;
    }
    fill_random(digest, 0x14);
    fill_random(plain, 0x80);
    result = verify(record + 0x100, key_size, &word, plain);
    if (result != 0) {
        goto end;
    }
    if (func_0011A2DC(plain + 0x20, D_003CF2A8, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    DNAS_END(func_003F19A0, 7, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 8, func_003F9208);
    copy_bytes(file_key, plain, 0x20);
    fill_random(plain, 0x80);
    fill_random((u8 *)&key_size, 4);
    from = file_key + 0x10;
    result = dnas_cipher_encrypt_in_place(pair, file_key, from, 8);
    if (result != 0) {
        goto end;
    }
    DNAS_END(func_003F19A0, 8, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 9, func_003F9208);
    copy_bytes_int(from, pair + 0x70, 0x10);
    from = record + header[0xA] * 0x10 + 0x580;
    to = record;
    DNAS_END(func_003F19A0, 9, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 10, func_003F9208);
    result = decrypt(file_key, length, from, to);
    if (result != 0) {
        goto end;
    }
    fill_random(file_key, 0x20);
    DNAS_END(func_003F19A0, 10, func_003F9208);
    DNAS_BEGIN(func_003F19A0, 11, func_003F9208);
    from = record + header[9] * 0x10;
    if (func_0011A2DC(from + size, D_003CF2C0, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    result = 0;
    DNAS_END(func_003F19A0, 11, func_003F9208);
    to = out;
    func_0011A41C(to, from, size);
end:
    DNAS_BEGIN(func_003F19A0, 12, func_003F9208);
    dnas_random_word(&word);
    length = word;
    dnas_random_word(&word);
    dnas_random_word(&word);
    dnas_random_word(&word);
    fill_random((u8 *)&pad, 4);
    fill_random((u8 *)&blocks, 4);
    for (i = 0; i < 0x14; i++) {
        digest[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
    }
    for (i = 0; i < 0x80; i++) {
        scratch[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
    }
    fill_random(header, 0x80);
    fill_random(first, 0x80);
    fill_random(body_key, 0x20);
    fill_random(file_key, 0x20);
    fill_random(key, 0x20);
    fill_random(own_key, 0x20);
    fill_random((u8 *)&key_size, 4);
    fill_random((u8 *)&digest_size, 4);
    fill_random((u8 *)&header_size, 4);
    fill_random((u8 *)&first_size, 4);
    fill_random((u8 *)&left_size, 4);
    DNAS_END(func_003F19A0, 12, func_003F9208);
    return result;
}
