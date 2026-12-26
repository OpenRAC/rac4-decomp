/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_packet.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef s32 (*MenuRecordCallback)(s32, s32, s32, s32, s32, s32);

extern void *(*rsa_default_method_getter)(void);
extern MenuRecordCallback D_004A19BC;
extern void *rsa_new_from_method(void *handle);

/* Creates an RSA object with the default method. */
void *rsa_new(void)
{
    return rsa_new_from_method(rsa_default_method_getter());
}

/* Stores the value in the global at 0x004A19BC. */
void rsa_set_verify_octet_string_method(MenuRecordCallback callback)
{
    D_004A19BC = callback;
}

/* Returns the certificate chain depth limit, probably: the first word of the block at +0xB8. */
u32 ssl_get_verify_depth(PalMenuPacketContext *ssl)
{
    return ssl->fB8.words[0];
}
