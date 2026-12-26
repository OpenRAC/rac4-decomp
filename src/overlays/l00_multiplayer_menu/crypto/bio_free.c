/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void *func_00517808(void);
extern s32 crypto_add_lock(void *, s32, s32, void *, s32);
extern void crypto_free_ex_data(s32 a, void *b, void *c);
extern char str_bio_lib_c[];

typedef struct BioMethod { u8 pad[0x20]; void (*destroy)(void *); } BioMethod;
typedef struct Bio {
    BioMethod *method;
    s64 (*callback)(struct Bio *, s32, s32, s32, s32, s32);
    u8 pad[0x24];
    u8 references[0x14];
    void *ex_data;
} Bio;

/* Drops one reference to a stream object; on the last one runs the callback, frees the extra
   data and calls the method's destroy hook. Returns 1 on success. */
s32 bio_free(Bio *bio) {
    s32 globals = *(s32 *)func_00517808();
    s32 ret;
    if (bio == 0) return 0;
    if (crypto_add_lock(bio->references, -1, 0x12, str_bio_lib_c, 0x7F) > 0) return 1;
    if (bio->callback != 0) {
        ret = (s32)bio->callback(bio, 1, 0, 0, 0, 1);
        if (ret <= 0) return ret;
    }
    if (bio->ex_data != 0) {
        crypto_free_ex_data(globals, bio, bio->ex_data);
        func_004FAD28(bio->ex_data);
    }
    if (bio->method != 0 && bio->method->destroy != 0) {
        bio->method->destroy(bio);
        func_004FAD28(bio);
    }
    return 1;
}
