#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct MenuFlags {
    u8 pad[4];
    u8 flags[2];
} MenuFlags;

typedef struct MenuRequest {
    s32 entry;
    s32 mode;
    s32 value;
    char prefix[15];
    char text[0x180];
} MenuRequest;

extern s32 libc_strlen(const char *);
extern char *libc_strncpy(char *, const char *, s32);
extern void text_from_utf8_n_mp(char *, const char *, s32);
extern s32 mp_message_type_parse(char *, s32 *, char **);
extern MenuFlags *mp_message_type_get(s32);
extern void mp_message_dispatch(MenuRequest *);

void func_L00_0070D2C0(s32 *arg0) {
    char parsed[0x40];
    MenuRequest req;
    s32 entry;
    char *text;
    MenuFlags *data;
    s32 mode;

    text_from_utf8_n_mp(parsed, (char *)arg0 + 0x2C, libc_strlen((char *)arg0 + 0x2C));
    if (mp_message_type_parse(parsed, &entry, &text) != 0) {
        data = mp_message_type_get(entry);
        mode = 2;
        if (arg0[2] == 0) {
            mode = 0;
        } else if (arg0[2] == 1) {
            mode = 1;
        }
        if (mode < 2 && data->flags[arg0[2]] != 0) {
            req.entry = entry;
            req.mode = mode;
            req.value = arg0[1];
            libc_strncpy(req.prefix, (char *)arg0 + 0xC, 14);
            req.prefix[14] = 0;
            libc_strncpy(req.text, text, 0x180);
            req.text[0x17F] = 0;
            mp_message_dispatch(&req);
        }
    }
}
