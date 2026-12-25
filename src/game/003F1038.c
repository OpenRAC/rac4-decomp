/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_003F9208(s32, s32, s32, u32);
extern s32 func_0011A2DC(const void *, const void *, u32);
extern s32 func_003F6188(void);
extern s32 func_003F61F0(void);
extern s32 func_003F6278(u32 *);
extern s32 func_003F8070(void *, u32, void *, void *);
extern s32 func_003F9498(void *, u32, void *, void *);
extern u8 D_003CF1D0[];
extern u8 D_003CF1E8[];
extern u8 D_003CF200[];
extern u8 D_003CF218[];

/* Overwrite size bytes at p with random ones. */
static __inline__ void fill_random(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = (u32)((f32)func_003F6188() / 2147483647.0f * 256.0f);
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
 * writes the record's length to *length. Every buffer is overwritten with random bytes after its use.
 * Returns 0, or a negative error. */
s32 func_003F1038(s32 size, u8 *data, u32 *length) {
    u8 state[0x80];
    u8 key[0x20];
    u8 plain[0x80];
    u32 word;
    u32 word1;
    u32 word2;
    s32 result;
    u32 first;
    u32 second;
    u32 i;
    u8 *label;
    s32 (*verify)(void *, u32, void *, void *) = func_003F8070;
    s32 (*decrypt)(void *, u32, void *, void *) = func_003F9498;

    func_003F61F0();
    DNAS_BEGIN(func_003F1038, 0, func_003F9208);
    result = verify(data + 0x300, 0x53, &word, plain);
    if (result != 0) {
        goto end;
    }
    label = plain + 0x20;
    if (func_0011A2DC(label, D_003CF1D0, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes(key, plain, 0x20);
    fill_random(plain, 0x80);
    DNAS_END(func_003F1038, 0, func_003F9208);
    DNAS_BEGIN(func_003F1038, 1, func_003F9208);
    result = decrypt(key, 0x80, data + 0x500, plain);
    if (result != 0) {
        goto end;
    }
    clear_bytes(key, 0x20);
    label = plain + 0xA;
    if (func_0011A2DC(label, D_003CF1E8, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    first = plain[5];
    second = plain[4];
    fill_random(plain, 0x80);
    result = verify(data, first, &word, plain);
    if (result != 0) {
        goto end;
    }
    DNAS_END(func_003F1038, 1, func_003F9208);
    DNAS_BEGIN(func_003F1038, 2, func_003F9208);
    label = plain + 4;
    if (func_0011A2DC(label, D_003CF200, 0x10) != 0) {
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
    result = verify(data + 0x280, second, &word, plain);
    if (result != 0) {
        goto end;
    }
    label = plain + 0xB;
    if (func_0011A2DC(label, D_003CF218, 0x10) != 0) {
        result = -10201;
        goto end;
    }
    copy_bytes((u8 *)&word, plain + 4, 4);
    *length = word;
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
        state[i] = (u32)((f32)func_003F6188() / 2147483647.0f * 256.0f);
    }
    fill_random(key, 0x20);
    func_003F6278(&word);
    func_003F6278(&word);
    func_003F6278(&word);
    DNAS_END(func_003F1038, 3, func_003F9208);
    return result;
}
