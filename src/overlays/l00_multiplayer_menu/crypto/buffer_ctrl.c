/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004DA368 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"


typedef struct BufferState {
    /* 0x00 */ s32 ibuf_size;
    /* 0x04 */ s32 obuf_size;
    /* 0x08 */ char *ibuf;
    /* 0x0C */ s32 ibuf_len;
    /* 0x10 */ s32 ibuf_off;
    /* 0x14 */ char *obuf;
    /* 0x18 */ s32 obuf_len;
    /* 0x1C */ s32 obuf_off;
} BufferState;

typedef struct BufferedBio {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ BufferState *state;
    /* 0x24 */ void *next_bio;
} BufferedBio;

extern void bio_reset_retry_flags(); /* declared in func_L39_004DA008 with its struct type */
extern s32 bio_write(void *, const char *, s32);
extern void bio_copy_next_retry(); /* declared in func_L39_004DA008 with its struct type */
extern void *libc_memcpy(void *, void *, s32);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern long bio_ctrl(void *, s32, long, void *);
extern s32 func_L00_00516C28(void *, s32, s32, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* OpenSSL 0.9.x crypto/bio/bf_buff.c, buffer_ctrl */
long buffer_ctrl(BufferedBio *bio, s32 cmd, long argument, void *parg) {
    void *dup_bio;
    BufferState *state;
    long result = 1;
    char *new_ibuf;
    char *new_obuf;
    s32 written;
    s32 i;
    s32 *ip;
    s32 new_ibuf_size;
    s32 new_obuf_size;

    state = bio->state;

    switch (cmd) {
    case 1:
        state->ibuf_off = 0;
        state->ibuf_len = 0;
        state->obuf_off = 0;
        state->obuf_len = 0;
        result = bio_ctrl(bio->next_bio, cmd, argument, parg);
        break;
    case 3:
        result = state->obuf_len;
        break;
    case 0x74:
        result = 0;
        new_ibuf = state->ibuf;
        for (i = state->ibuf_off; i < state->ibuf_len; i++) {
            if (new_ibuf[i] == '\n') {
                result++;
            }
        }
        break;
    case 13:
        result = state->obuf_len;
        if (result == 0) {
            result = bio_ctrl(bio->next_bio, cmd, argument, parg);
        }
        break;
    case 10:
        result = state->ibuf_len;
        if (result == 0) {
            result = bio_ctrl(bio->next_bio, cmd, argument, parg);
        }
        break;
    case 0x7A:
        if (argument > state->ibuf_size) {
            new_ibuf = crypto_malloc((s32)argument);
            if (new_ibuf == 0) {
                goto malloc_error;
            }
            if (state->ibuf != 0) {
                crypto_free(state->ibuf);
            }
            state->ibuf = new_ibuf;
        }
        state->ibuf_off = 0;
        state->ibuf_len = (s32)argument;
        libc_memcpy(state->ibuf, parg, (s32)argument);
        result = 1;
        break;
    case 0x75:
        if (parg != 0) {
            ip = (s32 *)parg;
            if (*ip == 0) {
                new_ibuf_size = (s32)argument;
                new_obuf_size = state->obuf_size;
            } else {
                new_ibuf_size = state->ibuf_size;
                new_obuf_size = (s32)argument;
            }
        } else {
            new_ibuf_size = (s32)argument;
            new_obuf_size = (s32)argument;
        }
        new_ibuf = state->ibuf;
        new_obuf = state->obuf;
        if (new_ibuf_size > 0x400 && new_ibuf_size != state->ibuf_size) {
            new_ibuf = crypto_malloc((s32)argument);
            if (new_ibuf == 0) {
                goto malloc_error;
            }
        }
        if (new_obuf_size > 0x400 && new_obuf_size != state->obuf_size) {
            new_obuf = crypto_malloc((s32)argument);
            if (new_obuf == 0) {
                if (new_ibuf != state->ibuf) {
                    crypto_free(new_ibuf);
                }
                goto malloc_error;
            }
        }
        if (state->ibuf != new_ibuf) {
            crypto_free(state->ibuf);
            state->ibuf = new_ibuf;
            state->ibuf_off = 0;
            state->ibuf_len = 0;
            state->ibuf_size = new_ibuf_size;
        }
        if (state->obuf != new_obuf) {
            crypto_free(state->obuf);
            state->obuf = new_obuf;
            state->obuf_off = 0;
            state->obuf_len = 0;
            state->obuf_size = new_obuf_size;
        }
        break;
    case 0x65:
        bio_reset_retry_flags(bio);
        result = bio_ctrl(bio->next_bio, cmd, argument, parg);
        bio_copy_next_retry(bio);
        break;
    case 11:
        if (state->obuf_len > 0) {
            for (;;) {
                bio_reset_retry_flags(bio);
                if (state->obuf_len > state->obuf_off) {
                    written = bio_write(bio->next_bio, &state->obuf[state->obuf_off], state->obuf_len - state->obuf_off);
                    bio_copy_next_retry(bio);
                    if (written <= 0) {
                        return written;
                    }
                    state->obuf_off += written;
                } else {
                    state->obuf_len = 0;
                    state->obuf_off = 0;
                    result = 1;
                    break;
                }
            }
        }
        result = bio_ctrl(bio->next_bio, cmd, argument, parg);
        break;
    case 12:
        dup_bio = parg;
        if (!func_L00_00516C28(dup_bio, 0x75, state->ibuf_size, 0) ||
            !func_L00_00516C28(dup_bio, 0x75, state->obuf_size, 1)) {
            result = 0;
        }
        break;
    default:
        result = bio_ctrl(bio->next_bio, cmd, argument, parg);
        break;
    }
    return result;
malloc_error:
    ERR_put_error(0x20, 0x6B, 0x21, 0, 0);
    return 0;
}
