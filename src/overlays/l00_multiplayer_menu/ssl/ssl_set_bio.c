/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C3BB8 */

extern void bio_free_all(void *arg0);

typedef struct Type1 {
    char _p0[0x24];
    struct Type1 *f24;
} Type1;

typedef struct {
    char _p0[0xC];
    Type1 *fC;
    Type1 *f10;
    Type1 *f14;
} Type2;

/* Sets the connection's read and write BIOs, popping the buffering BIO off and freeing the old
   BIOs that are no longer used. */
void SSL_set_bio(Type2 *ssl, Type1 *rbio, Type1 *wbio)
{
    if (ssl->f14 != NULL) {
        if (ssl->f10 == ssl->f14) {
            ssl->f10 = ssl->f10->f24;
            ssl->f14->f24 = NULL;
        }
    }
    if (ssl->fC != NULL && ssl->fC != rbio) {
        bio_free_all(ssl->fC);
    }
    if (ssl->f10 != NULL && ssl->f10 != wbio && ssl->fC != ssl->f10) {
        bio_free_all(ssl->f10);
    }
    ssl->fC = rbio;
    ssl->f10 = wbio;
}
