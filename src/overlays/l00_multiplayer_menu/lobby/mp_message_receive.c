/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/lobby/mp_message_receive.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct MenuFlags { u8 pad[4]; u8 flags[2]; } MenuFlags;

typedef struct MenuRequest {
    s32 entry;
    s32 mode;
    s32 value;
    char prefix[15];
    char text[0x180];
} MenuRequest;

extern s32 libc_strlen(const char *);
extern char *libc_strcpy(char *, const char *);
extern char *libc_strncpy(char *, const char *, s32);
extern void text_from_utf8_n_mp(char *, const char *, s32);
extern s32 mp_message_type_parse(char *, s32 *, char **);
extern MenuFlags *mp_message_type_get(s32);
extern void mp_message_dispatch(MenuRequest *);

/* Takes a received text message, decodes it, reads the type letter and, if that type is allowed
   in the message mode, queues a request with the sender id, name and text. */
void mp_message_receive(s32 *message) {
    char sender_name[16];
    char decoded[0x180];
    MenuRequest request;
    s32 entry;
    char *text;
    MenuFlags *type_entry;
    s32 mode;

    __builtin_memcpy(sender_name, message + 8, 14);
    sender_name[14] = 0;
    text_from_utf8_n_mp(decoded, (char *)message + 0x2F, libc_strlen((char *)message + 0x2F));
    if (mp_message_type_parse(decoded, &entry, &text) != 0) {
        type_entry = mp_message_type_get(entry);
        mode = 2;
        if (*(s32 *)((u8 *)message + 0x1C) == 0) {
            mode = 0;
        } else if (*(s32 *)((u8 *)message + 0x1C) == 1) {
            mode = 1;
        }
        if (mode < 2 && type_entry->flags[*(s32 *)((u8 *)message + 0x1C)] != 0) {
            request.entry = entry;
            request.mode = mode;
            request.value = *(s32 *)((u8 *)message + 0x18);
            libc_strcpy(request.prefix, sender_name);
            libc_strncpy(request.text, text, 0x180);
            request.text[0x17F] = 0;
            mp_message_dispatch(&request);
        }
    }
}
