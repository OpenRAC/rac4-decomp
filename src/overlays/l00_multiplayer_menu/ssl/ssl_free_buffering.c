/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C4E68 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


typedef struct S_004C4B30 S_004C4B30;

typedef struct {
    char _p0[0x2C];
    s32 (*f2C)(S_004C4B30 *);
} V_004C4B30;

struct S_004C4B30 {
    char _p0[0x8];
    V_004C4B30 *f8;
    char _pC[0x20 - 0xC];
    s32 (*f20)(S_004C4B30 *);
};

typedef struct E_004C4CA8 E_004C4CA8;

struct E_004C4CA8 {
    E_004C4CA8 *f0;
    E_004C4CA8 *f4;
    E_004C4CA8 *f8;
};

typedef struct {
    char _p0[0x10];
    void *write_bio;
    void *buffer_bio;
} S_004C4E68;

extern void *bio_pop(void *);
extern void bio_free(void *);

/* Pops the write buffer BIO off the connection, if there is one, and frees it. */
void ssl_free_buffering(void *ssl) {
    S_004C4E68 *s = ssl;
    void *next_bio;

    if (s->buffer_bio != 0) {
        if (s->buffer_bio == s->write_bio) {
            next_bio = bio_pop(s->buffer_bio);
            if (next_bio != 0) {
                s->write_bio = next_bio;
            }
        }
        bio_free(s->buffer_bio);
        s->buffer_bio = 0;
    }
}
