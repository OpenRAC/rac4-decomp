/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 crypto_add_lock(void *, s32, s32, void *, s32);
extern void bn_clear_free(void *);
extern void BN_MONT_CTX_free(void *);
extern void func_004FAD28(void *);
extern char str_dsa_lib_c[];

typedef struct {
    u8 pad0[0xC];
    void *p;
    void *q;
    void *g;
    void *f18;
    void *priv_key;
    void *kinv;
    void *r;
    void *f28;
    void *mont_p;
    u8 references;
} Obj;

/* Drops a reference to a DSA key under a lock and, when it was the last, frees its numbers, its
   Montgomery context and the key. */
void dsa_default_free(Obj *rsa) {
    if (rsa == 0) return;
    if (crypto_add_lock(&rsa->references, -1, 8, str_dsa_lib_c, 0x45) > 0) return;
    if (rsa->p != 0) bn_clear_free(rsa->p);
    if (rsa->q != 0) bn_clear_free(rsa->q);
    if (rsa->g != 0) bn_clear_free(rsa->g);
    if (rsa->f18 != 0) bn_clear_free(rsa->f18);
    if (rsa->priv_key != 0) bn_clear_free(rsa->priv_key);
    if (rsa->kinv != 0) bn_clear_free(rsa->kinv);
    if (rsa->r != 0) bn_clear_free(rsa->r);
    if (rsa->mont_p != 0) BN_MONT_CTX_free(rsa->mont_p);
    func_004FAD28(rsa);
}
