/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern char D_004AE220[];
extern char D_004AE230[];
extern char D_004AE240[];
extern char D_004AE250[];
extern char D_004AE268[];
extern char D_004AE278[];
extern char D_004AE290[];

extern s32 libc_strcmp(char *a, char *b);
extern void func_004FAD28(char *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 evp_cipher_ctx_new(void);
extern void evp_cipher_ctx_free(s32);
extern s32 func_L00_0051D6B8(s32, char *, s64 *, s32);
extern s32 pem_get_cipher_info(char *arg0, s32 arg1);
extern s32 func_L00_0051DBC8(s32, char **, char **, char **, s64 *);

/* Scans the stream for a PEM block matching name (accepting key label aliases), decrypts it if
   needed and passes the payload to decode. Returns the decoded object or 0. */
s32 pem_asn1_read_bio(s32 (*decode)(), char *name, s32 bio, s32 out, s32 password_cb) {
    char *label;
    char *header;
    char *payload;
    s64 payload_len;
    char *e;
    s32 result;
    s32 cipher_ctx;

    result = 0;
    label = NULL;
    header = NULL;
    e = NULL;
    payload = NULL;
    for (;;) {
        if (func_L00_0051DBC8(bio, &label, &header, &payload, &payload_len) == 0) {
            goto fail;
        }
        if (libc_strcmp(label, name) == 0
            || (libc_strcmp(label, D_004AE220) == 0 && libc_strcmp(name, D_004AE230) == 0)
            || (libc_strcmp(label, D_004AE240) == 0 && libc_strcmp(name, D_004AE230) == 0)
            || (libc_strcmp(label, D_004AE250) == 0 && libc_strcmp(name, D_004AE268) == 0)
            || (libc_strcmp(label, D_004AE278) == 0 && libc_strcmp(name, D_004AE290) == 0)) {
            break;
        }
        func_004FAD28(label);
        func_004FAD28(header);
        func_004FAD28(payload);
    }
    cipher_ctx = evp_cipher_ctx_new();
    if (cipher_ctx != 0 && pem_get_cipher_info(header, cipher_ctx) != 0 && func_L00_0051D6B8(cipher_ctx, payload, &payload_len, password_cb) != 0) {
        e = payload;
        if (libc_strcmp(name, D_004AE230) != 0) {
            goto other;
        }
        if (libc_strcmp(label, D_004AE220) == 0) {
            result = decode(6, out, &e, payload_len);
        } else if (libc_strcmp(label, D_004AE240) == 0) {
            result = decode(0x74, out, &e, payload_len);
        }
        goto check;
fail:
        return 0;
other:
        result = decode(out, &e, payload_len);
check:
        if (result == 0) {
            ERR_put_error(9, 0x67, 0x80D, 0, 0);
        }
    }
    func_004FAD28(label);
    func_004FAD28(header);
    func_004FAD28(payload);
    if (cipher_ctx != 0) {
        evp_cipher_ctx_free(cipher_ctx);
    }
    return result;
}
