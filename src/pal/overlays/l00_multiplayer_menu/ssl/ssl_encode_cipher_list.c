/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "pal/menu_packet.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

/* Writes each cipher of the list in wire format with the method and returns the number of bytes.
   A null buffer only measures them. */
s32 ssl_encode_cipher_list(PalMenuConnection *writer, MenuEntryArray *records, u8 *destination)
{
    u8 *begin;
    s32 index;

    if (records == NULL) {
        return 0;
    }
    begin = destination;
    for (index = 0; index < records->count; index++) {
        s32 written = writer->methods->f3C(records->entries[index], destination);
        if (destination != NULL) {
            destination += written;
        }
    }
    return (u32)destination - (u32)begin;
}

extern void *func_L00_00508260(void);
extern s32 func_L00_004FAFF0(s32 *object, s32 mode, s32 group, const char *file, s32 line);
extern void func_L00_0051B170(MenuEntryArray *list, PalMenuPacketContext *packet, MenuEntryArray **entries);
extern void func_L00_004F8EB0(HashTable *table);
extern void func_L00_004F83D8(void *object);
extern void sk_free(MenuEntryArray *array);
extern void ssl_cert_free(MenuResources *object);
extern void func_L00_00508810(MenuEntryArray *array, MenuEntryRelease release);
extern void ssl_dispatch_name_free(void *entry);
extern void func_L00_004F7EA0(void *entry);
extern const char D_L00_004ACB70[];

/* Drops a reference to the context; when none is left, flushes its session cache and frees its
   stores, lists, certificate and the context. */
void func_L00_005009A8(PalMenuPacketContext *packet)
{
    PalMenuPacketRegistry *registry = func_L00_00508260();
    MenuEntryArray *list = registry->f8;

    if (packet == NULL) {
        return;
    }
    if (func_L00_004FAFF0(&packet->f78, -1, 0xC, D_L00_004ACB70, 0x5D5) > 0) {
        return;
    }

    func_L00_0051B170(list, packet, &packet->fF8);
    if (packet->f1C != NULL) {
        func_L00_00507FF0(packet, 0);
        func_L00_004F8EB0(packet->f1C);
    }
    if (packet->f18 != NULL) {
        func_L00_004F83D8(packet->f18);
    }
    if (packet->f10 != NULL) {
        sk_free(packet->f10);
    }
    if (packet->f14 != NULL) {
        sk_free(packet->f14);
    }
    if (packet->fA0 != NULL) {
        ssl_cert_free(packet->fA0);
    }
    if (packet->fE0 != NULL) {
        func_L00_00508810(packet->fE0, ssl_dispatch_name_free);
    }
    if (packet->f110 != NULL) {
        func_L00_00508810(packet->f110, func_L00_004F7EA0);
    }
    crypto_free(packet);
}

extern void *libc_memset(void *dest, s32 value, u32 size);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);
extern MenuResources *func_L00_004FF728(void);
extern HashTable *func_L00_004F8D88(HashFunction hash, HashCompare compare);
extern u64 func_L00_00528B00(s32);
extern s32 func_L00_00528B30(s32, s32);
extern void *ssl_dispatch_store_new(void);
extern s32 ssl_get_ex_data_x509_store_ctx_idx(void);
extern void ssl_create_cipher_list(PalMenuConnectionMethods *owner, MenuEntryArray **left, MenuEntryArray **right, const char *ciphers);
extern void *func_L00_0051AE70(const char *name);
extern s32 ssl_test_algorithms(s32 flag);
extern MenuEntryArray *func_L00_00508528__pal(s32 mode);
extern const char D_L00_004ACB00[];
extern const char D_L00_004ACB30[];
extern const char D_L00_004ACB40[];
extern const char D_L00_004ACB50[];
extern const char D_L00_004ACB60[];

/* Creates an SSL context for a method: defaults, session cache, certificate container, cipher
   list and digests. Returns it, or null after reporting an error. */
PalMenuPacketContext *ssl_ctx_new(PalMenuConnectionMethods *owner)
{
    PalMenuPacketRegistry *registry = func_L00_00508260();
    MenuEntryArray *list = registry->f8;
    PalMenuPacketContext *packet;

    if (owner == NULL) {
        func_L00_004F89C8(0x14, 0xA8, 0xC4, NULL, 0);
        return NULL;
    }

    packet = func_L00_004FB1D8(sizeof(*packet));
    if (packet == NULL) {
        goto fail;
    }

    libc_memset(packet, 0, sizeof(*packet));
    packet->f30 = 2;
    packet->f20 = 0x5000;
    packet->methods = owner;
    packet->f18 = NULL;
    packet->f28 = NULL;
    packet->f2C = NULL;
    packet->f38 = owner->f50();
    packet->f40 = NULL;
    packet->f44 = NULL;
    packet->f48 = NULL;
    libc_memset(packet->f4C, 0, sizeof(packet->f4C));
    packet->f7C = NULL;
    packet->f80 = NULL;
    packet->f84 = NULL;
    packet->f88 = NULL;
    packet->f8C = NULL;
    packet->f90 = NULL;
    packet->f94 = NULL;
    packet->f98 = NULL;
    packet->f9C = NULL;
    packet->fA4 = NULL;
    packet->fAC = NULL;
    packet->fB0 = NULL;
    packet->f78 = 1;
    packet->fA8 = -1;
    packet->fA0 = func_L00_004FF728();
    if (packet->fA0 == NULL) {
        goto fail;
    }

    packet->fD8 = NULL;
    packet->fDC = NULL;
    packet->f1C = func_L00_004F8D88(func_L00_00528B00, func_L00_00528B30);
    if (packet->f1C == NULL) {
        goto fail;
    }

    packet->f18 = ssl_dispatch_store_new();
    if (packet->f18 != NULL && ssl_get_ex_data_x509_store_ctx_idx() < 0) {
        func_L00_004F89C8(0x14, 0xA8, 0x10D, NULL, 0);
        goto fail;
    }

    ssl_create_cipher_list(packet->methods, &packet->f10, &packet->f14, D_L00_004ACB00);
    if (packet->f10 == NULL || packet->f10->count <= 0) {
        func_L00_004F89C8(0x14, 0xA8, 0xA1, NULL, 0);
        goto cleanup;
    }

    packet->f100 = func_L00_0051AE70(D_L00_004ACB30);
    if (packet->f100 == NULL) {
        func_L00_004F89C8(0x14, 0xA8, 0xF1, NULL, 0);
        goto cleanup;
    }
    packet->f104 = func_L00_0051AE70(D_L00_004ACB40);
    if (packet->f104 == NULL) {
        func_L00_004F89C8(0x14, 0xA8, 0xF2, NULL, 0);
        goto cleanup;
    }
    packet->f108 = func_L00_0051AE70(D_L00_004ACB50);
    if (packet->f108 == NULL) {
        func_L00_004F89C8(0x14, 0xA8, 0xF3, NULL, 0);
        goto cleanup;
    }
    if (ssl_test_algorithms(2) != 0) {
        packet->f10C = func_L00_0051AE70(D_L00_004ACB60);
        if (packet->f10C == NULL) {
            func_L00_004F89C8(0x14, 0xA8, 0x44E, NULL, 0);
            goto cleanup;
        }
    } else {
        packet->f10C = NULL;
    }

    packet->fE0 = func_L00_00508528__pal(0);
    if (packet->fE0 == NULL) {
        goto fail;
    }
    crypto_new_ex_data(list, packet, &packet->fF8);
    packet->f118 = 0x1000;
    packet->f114 = 0x4000;
    packet->f110 = NULL;
    return packet;

fail:
    func_L00_004F89C8(0x14, 0xA8, 0x21, NULL, 0);
cleanup:
    if (packet != NULL) {
        func_L00_005009A8(packet);
    }
    return NULL;
}
