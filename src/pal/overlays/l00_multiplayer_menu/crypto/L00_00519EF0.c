/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern u8 D_0049FC70[];
extern u8 D_0049FCA0[];
extern u8 D_0049FCD0[];
extern u8 D_0049FD60[];
extern u8 D_0049FD90[];
extern u8 D_0049FE80[];
extern u8 D_0049FF58[];

void *func_L00_00519EF0__pal(void)
{
    return D_0049FC70;
}

/* Returns the single DES CBC cipher descriptor. */
void *func_L00_0051A068(void)
{
    return D_0049FCA0;
}

void *func_L00_0051A0D8(void)
{
    return D_0049FCD0;
}

/* Returns the pass-through cipher descriptor. */
void *evp_enc_null(void)
{
    return D_0049FD60;
}

void *func_L00_0051A2B0(void)
{
    return D_0049FD90;
}

/* Returns one of the digest method descriptors registered at startup. */
void *func_L00_0051B988__pal(void)
{
    return D_0049FE80;
}

void *func_L00_0051B9B8(void)
{
    return D_0049FF58;
}

typedef struct {
    u32 words[2];
} MenuDescriptorRecord;

typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[4];
    MenuDescriptorRecord f0C;
    u8 pad14[0x18];
    MenuDescriptorRecord f2C;
    u8 pad34[0x44];
    unsigned long *f78;
} MenuDescriptor;

extern s32 des_set_key(u8 *out, unsigned long *state);
extern void func_L00_0053F670(void *out, s32 format, u64 count, void *state,
                             MenuDescriptorRecord *record, s32 mode);
extern void func_L00_005215B0(void *out, s32 format, u64 count, void *state,
                             MenuDescriptorRecord *record, s32 mode);

extern s32 evp_cipher_ctx_key_length(MenuDescriptor *descriptor);
extern void rc4_set_key(void *schedule, s32 size, const void *key);
extern void func_L00_00525F10(void *schedule, u64 size, void *out, const void *in);
extern void *libc_memcpy(void *dest, const void *source, u32 size);

/* Saves the IV in the cipher context and, given a key, builds its DES key schedule. */
void des_cbc_init(MenuDescriptor *descriptor, void *out, const MenuDescriptorRecord *record)
{
    unsigned long *state = descriptor->f78;

    if (record != NULL) {
        descriptor->f0C = *record;
    }
    descriptor->f2C = descriptor->f0C;
    if (out != NULL) {
        des_set_key(out, state);
    }
}

/* Encrypts or decrypts length bytes with DES in CBC mode, using the context's schedule, IV and
   direction. */
void des_cbc_cipher(MenuDescriptor *descriptor, s32 format, void *out, u32 count)
{
    func_L00_0053F670(out, format, count, descriptor->f78, &descriptor->f2C, descriptor->f04);
}

void func_L00_0051A1C0(MenuDescriptor *descriptor, s32 format, void *out, u32 count)
{
    func_L00_005215B0(out, format, count, descriptor->f78, &descriptor->f2C, descriptor->f04);
}

/* Copies inl bytes from in to out unless they are the same buffer. */
void null_cipher_copy(MenuDescriptor *descriptor, void *dest, const void *source, u32 size)
{
    if (source != dest) {
        libc_memcpy(dest, source, size);
    }
}

void func_L00_0051A220(MenuDescriptor *descriptor, const void *key)
{
    u8 *state = (u8 *)descriptor->f78;

    if (key != NULL) {
        libc_memcpy(state, key, evp_cipher_ctx_key_length(descriptor));
    }
    rc4_set_key(state + 0x10, evp_cipher_ctx_key_length(descriptor), state);
}

void func_L00_0051A290(MenuDescriptor *descriptor, const void *in, void *out, u32 size)
{
    func_L00_00525F10((u8 *)descriptor->f78 + 0x10, size, out, in);
}
