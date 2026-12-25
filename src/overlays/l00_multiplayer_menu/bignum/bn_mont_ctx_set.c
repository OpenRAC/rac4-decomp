/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s64 *p;
    s32 n;
    s32 pad[5];
} Buf;

typedef struct {
    s64 *f0;
    s32 f4;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 ri;
    char rr[0x14];
    char n[0x28];
    s64 n0;
} MontContext;

extern void func_00538180(Buf *);
extern void bn_mod(void *, void *, void *, s32);
extern s32 bn_num_bits(Type2 *);
extern void bn_free(void *);
extern void func_L00_00538098(void *, s32);
extern void bn_copy(void *, Type2 *);
extern void func_L00_00538508(void *, s32);
extern void bn_lshift(void *, void *, s32);
extern void bn_sub_word(void *, s32);
extern s64 bn_div_words(s64, s64, s64);
extern s32 word_mod_inverse(s64);
extern s32 func_L00_00546F50(void *, s32);

/* Fills a Montgomery context for a modulus: copies it, computes the word count, the negated
   inverse of its low word and R squared mod N. Returns 0 for a zero modulus, else 1. */
s32 bn_mont_ctx_set(MontContext *mont, Type2 *modulus, s32 ctx) {
    Buf buf;
    void *mont_n;
    void *mont_rr;
    s64 low_word;
    s64 a;
    s64 b;

    if (modulus->f4 == 0) {
        return 0;
    }
    mont_n = mont->n;
    func_00538180(&buf);
    bn_copy(mont_n, modulus);
    mont_rr = mont->rr;
    mont->f0 = 1;
    mont->ri = (bn_num_bits(modulus) + 63) / 64;
    func_L00_00538508(mont_rr, 0);
    func_L00_00546F50(mont_rr, 0x40);
    low_word = *modulus->f0;
    func_L00_00538508(&buf, word_mod_inverse(low_word));
    bn_lshift(&buf, &buf, 0x40);
    if (buf.n != 0 && (buf.n != 1 || buf.p[0] != 0)) {
        bn_sub_word(&buf, 1);
    } else {
        func_L00_00538508(&buf, -1);
    }
    a = 0;
    if (buf.n >= 2) {
        a = buf.p[1];
    }
    if (buf.n > 0) {
        b = buf.p[0];
    } else {
        b = 0;
    }
    mont->n0 = bn_div_words(a, b, low_word);
    bn_free(&buf);
    func_L00_00538508(mont_rr, 0);
    func_L00_00546F50(mont_rr, mont->ri << 7);
    bn_mod(mont_rr, mont_rr, mont_n, ctx);
    func_L00_00538098(mont_rr, mont->ri);
    return 1;
}
