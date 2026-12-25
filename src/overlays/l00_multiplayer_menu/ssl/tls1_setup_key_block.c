/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    char pad0[0x184];
    s32 unk184;
    void *unk188;
    s32 unk18C;
    s32 unk190;
} Sub54;

typedef struct {
    char pad0[0xAC];
    s32 unkAC;
} SubB0;

typedef struct {
    char pad0[0x54];
    s32 unk54;
    char pad58[0xB0 - 0x58];
    SubB0 *unkB0;
} Obj;

extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);
extern s32 func_0051A6E0(s32);
extern s32 func_0051A6F8(s32);
extern s32 func_0051A700(s32);
extern void ERR_put_error(int, int, int, int, int);
extern void *crypto_malloc(unsigned int);
extern s32 func_L00_005061D0(s32, s32 *, s32 *);
extern void func_L00_00527D88(Obj *);
extern s32 tls1_generate_key_block(Obj *, void *, void *, s32);

/* Selects the cipher and digest of the session, allocates the key block and fills it, unless one
   already exists. Returns 1 on success and 0 on failure. */
s32 tls1_setup_key_block(Obj *ssl) {
    s32 buf[2];
    s32 key_block_length;
    void *key_block;
    void *scratch;

    if (((Sub54 *)ssl->unk54)->unk184 != 0) {
        return 1;
    }
    if (func_L00_005061D0(ssl->unkB0->unkAC, &buf[0], &buf[1]) == 0) {
        ERR_put_error(0x14, 0xD4, 0x8A, 0, 0);
        return 0;
    }
    ((Sub54 *)ssl->unk54)->unk18C = buf[0];
    ((Sub54 *)ssl->unk54)->unk190 = buf[1];
    key_block_length = func_0051A6F8(buf[0]) + func_0051A6E0(buf[1]) + func_0051A700(buf[0]);
    key_block_length = key_block_length * 2 + 1;
    func_L00_00527D88(ssl);
    key_block = crypto_malloc(key_block_length);
    if (key_block != 0 && (scratch = crypto_malloc(key_block_length)) != 0) {
        ((Sub54 *)ssl->unk54)->unk184 = key_block_length;
        ((Sub54 *)ssl->unk54)->unk188 = key_block;
        if (tls1_generate_key_block(ssl, key_block, scratch, key_block_length) != 0) {
            libc_memset(scratch, 0, key_block_length);
            func_004FAD28(scratch);
            return 1;
        }
    } else {
        ERR_put_error(0x14, 0xD4, 0x21, 0, 0);
    }
    return 0;
}
