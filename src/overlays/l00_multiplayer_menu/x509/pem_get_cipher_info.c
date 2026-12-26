/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_strncmp(char *, char *, s32);
extern s32 func_0051A700(s32);
extern void ERR_put_error(int, int, int, int, int);
extern s32 evp_decrypt_init(s32, s32, s32, void *);
extern void evp_cipher_ctx_cleanup(s32);
extern s32 evp_get_cipher_by_name(char *);
extern s32 pem_decode_iv(char **, void *, s32);
extern char str_proc_type[];
extern char str_encrypted[];
extern char str_dek_info[];

/* Parses the PEM Proc-Type and DEK-Info header lines into a cipher context with its IV. Returns
   1 for a valid or empty header, 0 on error. */
s32 pem_get_cipher_info(char *header, s32 ctx) {
    char iv[0x20];
    s32 cipher;
    char saved;
    char *name;

    evp_cipher_ctx_cleanup(ctx);
    if (header == 0) return 1;
    if (*header == 0 || *header == '\n') return 1;
    if (libc_strncmp(header, str_proc_type, 11) != 0) {
        ERR_put_error(9, 0x76, 0x6B, 0, 0);
        return 0;
    }
    header += 11;
    if (*header != '4') return 0;
    header++;
    if (*header != ',') return 0;
    header++;
    if (libc_strncmp(header, str_encrypted, 9) != 0) {
        ERR_put_error(9, 0x76, 0x6A, 0, 0);
        return 0;
    }
    for (; *header != '\n' && *header != 0; header++) {
    }
    if (*header == 0) {
        ERR_put_error(9, 0x76, 0x70, 0, 0);
        return 0;
    }
    header++;
    if (libc_strncmp(header, str_dek_info, 10) != 0) {
        ERR_put_error(9, 0x76, 0x69, 0, 0);
        return 0;
    }
    header += 10;
    name = header;
    saved = *header;
    while ((saved >= 'A' && saved <= 'Z') || saved == '-' || (saved >= '0' && saved <= '9')) {
        header++;
        saved = *header;
    }
    *header = 0;
    cipher = evp_get_cipher_by_name(name);
    *header = saved;
    header++;
    if (cipher == 0) {
        ERR_put_error(9, 0x76, 0x72, 0, 0);
        return 0;
    }
    if (pem_decode_iv(&header, iv, func_0051A700(cipher)) == 0) return 0;
    return evp_decrypt_init(ctx, cipher, 0, iv);
}
