#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct SFile {
    char pad0[0xE];
    s16 h;
    char pad10[0x44];
    s32 fd;
} SFile;

extern s32 libc_close_r(s32 a, s32 b);
extern s32 str_ratchet3_lobby_use_p2_p(void *);
extern void libc_strcmp(void *r, s32 (*fn)(void *));

/* Compares the key with the reserved name `str_ratchet3_lobby_use_p2_p` and ignores the result; the value is not
   used. */
void mp_news_apply_setting(void *key) {
    libc_strcmp(key, str_ratchet3_lobby_use_p2_p);
}
