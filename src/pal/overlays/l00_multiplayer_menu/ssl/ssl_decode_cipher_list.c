/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "menu_entry_array.h"
#include "names/pal/levels.h"

extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);
extern MenuEntryArray *sk_new(s32);
extern void func_L00_00508240(void *);
extern void sk_free(MenuEntryArray *);

/* Decodes a wire-format cipher list into a stack of ciphers, reusing the caller's stack if
   given. Returns the stack, or null on a bad length or allocation error. */
MenuEntryArray *ssl_decode_cipher_list(PalMenuConnection *connection, u8 *buffer, s32 length, MenuEntryArray **out) {
    s32 size = connection->methods->f3C(NULL, NULL);
    MenuEntryArray *array;
    s32 done;

    if (length % size != 0) {
        ERR_put_error_pal(0x14, 0xA2, 0x97, NULL, 0);
        return NULL;
    }
    if (out == NULL || *out == NULL) {
        array = sk_new(0);
    } else {
        array = *out;
        func_L00_00508240(array);
    }
    done = 0;
    while (done < length) {
        void *item = connection->methods->f38(buffer);

        buffer += size;
        if (item != NULL) {
            if (ssl_session_list_add(array, (s32)item) == 0) {
                ERR_put_error_pal(0x14, 0xA2, 0x21, NULL, 0);
                if (out != NULL) {
                    if (*out != NULL) {
                        goto reject;
                    }
                }
                goto fail;
            }
        }
        done += size;
    }
    if (out != NULL) {
        *out = array;
    }
    return array;
fail:
    sk_free(array);
reject:
    return NULL;
}
