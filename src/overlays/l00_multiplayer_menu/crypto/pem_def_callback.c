/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xC];
    void *error_stream;
} ImpureData;

extern ImpureData *libc_impure_ptr;
extern s8 str_enter_pem_pass_phrase[];
extern char str_pass_phrase_is_too_short_must[];
extern s32 pem_get_prompt(void);
extern s32 read_pass_string(s32, s32, s8 *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *libc_memset(void *, s32, u32);
extern s32 libc_strlen(const char *);
extern s32 func_11C978(void *, const char *, ...);

/* Prompts for a string of at least four characters, clearing it on cancel. */
s32 PEM_def_callback(char *buffer, s32 capacity, s32 verify)
{
    s32 length;
    s8 *prompt = (s8 *)pem_get_prompt();
    if (prompt == NULL) {
        prompt = str_enter_pem_pass_phrase;
    }
    for (;;) {
        if (read_pass_string((s32)buffer, capacity, prompt, verify) != 0) {
            ERR_put_error(9, 0x77, 0x6D, 0, 0);
            libc_memset(buffer, 0, capacity);
            return -1;
        }
        length = libc_strlen(buffer);
        if (length >= 4) {
            return length;
        }
        func_11C978(libc_impure_ptr->error_stream, str_pass_phrase_is_too_short_must, 4);
    }
}
