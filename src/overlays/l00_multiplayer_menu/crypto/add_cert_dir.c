/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_00500C78 (src/levels/39_multiplayer_menu/L39_00500A90.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 add_cert_dir(void *, s32, s32);

extern void *crypto_malloc(s32 size);
extern void crypto_free(void *p);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 libc_strlen(const char *);
extern s32 libc_strncmp(const char *, const char *, s32);
extern char *libc_strncpy(char *, const char *, s32);
extern void *libc_memcpy(void *, const void *, s32);
typedef struct CertDirList {
    s32 unk0;
    s32 count;
    char **names;
    s32 *values;
    s32 capacity;
} CertDirList;
/* Appends each entry of a colon-separated directory list, with its type, to the lookup's arrays,
   growing them as needed. Returns 0 on an empty string or failed allocation. */
s32 add_cert_dir(void *dir_data, s32 dirs, s32 type) {
    CertDirList *self = dir_data;
    char *str = (char *)dirs;
    char *cur;
    char *tok;
    char *start;
    s32 name_length;
    s32 i;
    char **names;
    s32 *values;

    if (str == 0 || libc_strlen(str) == 0) {
        return 0;
    }
    cur = str;
    tok = cur;
    for (;;) {
        goto test;
    adv:
        cur++;
    test:
        if (*cur != ':' && *cur != 0) {
            goto adv;
        }
        start = tok;
        name_length = cur - start;
        tok = cur + 1;
        if (name_length == 0) {
            continue;
        }
        for (i = 0; i < self->count; i++) {
            libc_strncmp(self->names[i], start, name_length);
        }
        if (self->capacity < self->count + 1) {
            self->capacity += 10;
            names = crypto_malloc(self->capacity * 4);
            values = crypto_malloc(self->capacity * 4);
            if (names == 0 || values == 0) {
                ERR_put_error(0xB, 0xD5, 0x21, 0, 0);
                return 0;
            }
            libc_memcpy(names, self->names, (self->capacity - 10) * 4);
            libc_memcpy(values, self->values, (self->capacity - 10) * 4);
            if (self->names != 0) {
                crypto_free(self->names);
            }
            if (self->values != 0) {
                crypto_free(self->values);
            }
            self->names = names;
            self->values = values;
        }
        self->values[self->count] = type;
        self->names[self->count] = crypto_malloc(name_length + 1);
        if (self->names[self->count] == 0) {
            return 0;
        }
        libc_strncpy(self->names[self->count], start, name_length);
        self->names[self->count][name_length] = 0;
        self->count++;
        if (*cur == 0) {
            break;
        }
        goto adv;
    }
    return 1;
}
