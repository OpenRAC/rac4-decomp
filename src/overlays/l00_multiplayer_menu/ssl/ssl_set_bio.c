/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C3BB8 */

extern void bio_free_all(void *arg0);

typedef struct Type1 {
    char _p0[0x24];
    struct Type1 *next_bio;
} Type1;

typedef struct {
    char _p0[0xC];
    Type1 *read_bio;
    Type1 *write_bio;
    Type1 *buffer_bio;
} Type2;

/* Sets the connection's read and write BIOs, popping the buffering BIO off and freeing the old
   BIOs that are no longer used. */
void SSL_set_bio(Type2 *ssl, Type1 *rbio, Type1 *wbio)
{
    if (ssl->buffer_bio != NULL) {
        if (ssl->write_bio == ssl->buffer_bio) {
            ssl->write_bio = ssl->write_bio->next_bio;
            ssl->buffer_bio->next_bio = NULL;
        }
    }
    if (ssl->read_bio != NULL && ssl->read_bio != rbio) {
        bio_free_all(ssl->read_bio);
    }
    if (ssl->write_bio != NULL && ssl->write_bio != wbio && ssl->read_bio != ssl->write_bio) {
        bio_free_all(ssl->write_bio);
    }
    ssl->read_bio = rbio;
    ssl->write_bio = wbio;
}
