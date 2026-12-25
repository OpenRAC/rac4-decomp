/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_004FAAF0(void *, s32, s32, void *, s32);
extern void bn_clear_free(void *);
extern void BN_MONT_CTX_free(void *);
extern void func_004FAD28(void *);
extern char D_004B0828[];

typedef struct {
    u8 pad0[0xC];
    void *f0C;
    void *f10;
    void *f14;
    void *f18;
    void *f1C;
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    u8 f30;
} Obj;

/* Drops a reference to an RSA key under a lock and, when it was the last, frees its numbers, its
   Montgomery context and the key. */
void RSA_free(Obj *rsa) {
    if (rsa == 0) return;
    if (func_L00_004FAAF0(&rsa->f30, -1, 8, D_004B0828, 0x45) > 0) return;
    if (rsa->f0C != 0) bn_clear_free(rsa->f0C);
    if (rsa->f10 != 0) bn_clear_free(rsa->f10);
    if (rsa->f14 != 0) bn_clear_free(rsa->f14);
    if (rsa->f18 != 0) bn_clear_free(rsa->f18);
    if (rsa->f1C != 0) bn_clear_free(rsa->f1C);
    if (rsa->f20 != 0) bn_clear_free(rsa->f20);
    if (rsa->f24 != 0) bn_clear_free(rsa->f24);
    if (rsa->f2C != 0) BN_MONT_CTX_free(rsa->f2C);
    func_004FAD28(rsa);
}
