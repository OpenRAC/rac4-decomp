/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_packet.h"
#include "names/pal/levels.h"

typedef s32 (*MenuRecordCallback)(s32, s32, s32, s32, s32, s32);

extern void *(*D_004A19AC)(void);
extern MenuRecordCallback D_004A19BC;
extern void *rsa_new_from_method(void *handle);

/* Creates an RSA object with the default method. */
void *func_L00_005267A8(void)
{
    return rsa_new_from_method(D_004A19AC());
}

/* Stores the value in the global at 0x004A19BC. */
void func_L00_00526FF8(MenuRecordCallback callback)
{
    D_004A19BC = callback;
}

/* Returns the certificate chain depth limit, probably: the first word of the block at +0xB8. */
u32 ssl_get_verify_depth(PalMenuPacketContext *ssl)
{
    return ssl->fB8.words[0];
}
