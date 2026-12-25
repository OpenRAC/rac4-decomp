#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern void func_005C17B0(void *, void *, s32);
extern void *mp_message_type_get(u32 arg0);
extern s32 mp_message_type_parse(u8 *arg0, s32 *arg1, u8 **arg2);
extern void mp_message_dispatch(s32 *arg0);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[32];
    u8 f2C[64];
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[15];
    char f1B[384];
} Type2;

typedef struct {
    u8 f0[4];
    u8 f4[2];
} Type3;

/* Parse the message and dispatch it if the selected entry is enabled. */
void func_L00_007094D8(Type1 *arg0)
{
    u8 input[64];
    Type2 message;
    s32 id;
    u8 *body;
    u8 *text = arg0->f2C;
    Type3 *entry;
    s32 index;

    func_005C17B0(input, text, libc_strlen(text));
    if (mp_message_type_parse(input, &id, &body) == 0) {
        return;
    }

    entry = mp_message_type_get(id);
    index = 2;
    if (arg0->f8 == 0) {
        index = 0;
    } else if (arg0->f8 == 1) {
        index = 1;
    }
    if (index >= 2) {
        return;
    }

    if (entry->f4[arg0->f8] != 0) {
        message.f0 = id;
        message.f4 = index;
        message.f8 = arg0->f4;
        libc_strncpy(message.fC, arg0->fC, 14);
        message.fC[14] = 0;
        libc_strncpy(message.f1B, (char *)body, 384);
        message.f1B[383] = 0;
        mp_message_dispatch(&message.f0);
    }
}
