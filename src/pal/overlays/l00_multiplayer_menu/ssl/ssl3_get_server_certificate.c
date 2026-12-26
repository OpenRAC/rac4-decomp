/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

typedef struct {
    void *object;
    void *descriptor;
} Resource;

struct MenuResources {
    s32 kind;
    Resource *current;
    u8 pad08[0x38];
    Resource items[5];
    MenuEntryArray *entries;
    s32 f6C;
};

typedef struct {
    MenuResources *resources;
    void *primary;
} SessionItems;

extern s64 ssl3_get_message(PalMenuConnection *, s32, s32, s32, u64, s32 *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern MenuEntryArray *sk_new(s32);
extern void *ssl_dispatch_cert_decode(void *, u8 **, u64);
extern s32 ssl_verify_peer_chain(PalMenuConnection *, MenuEntryArray *);
extern s32 ssl_verify_error_to_alert(s64);
extern void *ssl_cert_new(void);
extern void ssl_cert_free(MenuResources *);
extern void *ssl_dispatch_public_key(void *);
extern s32 ssl_missing_key_parameters(void *);
extern s32 ssl_cert_type(void *, void *);
extern void ssl_dispatch_cert_retain(void *);
extern void ssl_dispatch_cert_free(void *);
extern s32 ssl3_send_alert(PalMenuConnection *, s32, s32);
extern void sk_pop_free(MenuEntryArray *, MenuEntryRelease);

/* Read the menu records and keep the first item in its resource slot. */
s32 ssl3_get_server_certificate(PalMenuConnection *s)
{
    s32 ready;
    u8 *next;
    s32 result = -1;
    s32 error;
    u8 *p;
    u64 size, total, amount, offset;
    void *item = NULL;
    MenuEntryArray *entries = NULL;
    MenuResources *resources;
    void *descriptor;
    s32 kind;

    amount = 0x19000;
    if (*(u64 *)(s->pad118 + 8)) amount = *(u64 *)(s->pad118 + 8);

    size = ssl3_get_message(s, 0x1130, 0x1131, -1, amount, &ready);
    if (!ready) return (s32)size;
    if (*(s32 *)(s->state->pad124 + 0x34) == 12) {
        *(s32 *)(s->state->pad164 + 4) = 1;
        return 1;
    }
    if (*(s32 *)(s->state->pad124 + 0x34) != 11) {
        error = 10;
        ERR_put_error(20, 144, 0x72, 0, 0);
        goto alert;
    }
    p = s->pendingBuffer->data;
    entries = sk_new(0);
    if (!entries) {
        ERR_put_error(20, 144, 0x21, 0, 0);
        goto cleanup;
    }
    total = ((u64)p[0] << 16) | ((u64)p[1] << 8) | p[2];
    p += 3;
    if (total + 3 != size) {
        error = 50;
        ERR_put_error(20, 144, 0x9F, 0, 0);
        goto alert;
    }
    for (offset = 0; offset < total; offset += 3 + amount) {
        amount = ((u64)p[0] << 16) | ((u64)p[1] << 8) | p[2];
        p += 3;
        if (amount + offset + 3 > total) {
            error = 50;
            ERR_put_error(20, 144, 0x87, 0, 0);
            goto alert;
        }
        next = p;
        item = ssl_dispatch_cert_decode(NULL, &next, amount);
        if (!item) {
            error = 42;
            ERR_put_error(20, 144, 0x80D, 0, 0);
            goto alert;
        }
        if (next != p + amount) {
            error = 50;
            ERR_put_error(20, 144, 0x87, 0, 0);
            goto alert;
        }
        if (!sk_push(entries, (s32)item)) {
            ERR_put_error(20, 144, 0x21, 0, 0);
            goto cleanup;
        }
        item = NULL;
        p = next;
    }
    kind = ssl_verify_peer_chain(s, entries);
    if (s->fB4 && !kind) {
        error = ssl_verify_error_to_alert(s->fE8);
        ERR_put_error(20, 144, 0x86, 0, 0);
        goto alert;
    }
    resources = ssl_cert_new();
    if (!resources) goto cleanup;
    if (((SessionItems *)s->fB0->pad90)->resources)
        ssl_cert_free(((SessionItems *)s->fB0->pad90)->resources);
    ((SessionItems *)s->fB0->pad90)->resources = resources;
    resources->entries = entries;
    item = entries->entries[0];
    entries = NULL;
    descriptor = ssl_dispatch_public_key(item);
    if (!descriptor || ssl_missing_key_parameters(descriptor)) {
        item = NULL;
        error = 2;
        ERR_put_error(20, 144, 0xEF, 0, 0);
        goto alert;
    }
    kind = ssl_cert_type(item, descriptor);
    if (kind < 0) {
        item = NULL;
        error = 2;
        ERR_put_error(20, 144, 0xF7, 0, 0);
        goto alert;
    }
    resources->kind = kind;
    ssl_dispatch_cert_retain(item);
    if (resources->items[kind].object) ssl_dispatch_cert_free(resources->items[kind].object);
    resources->items[kind].object = item;
    resources->current = &resources->items[kind];
    if (s->fB0 && ((SessionItems *)s->fB0->pad90)->primary)
        ssl_dispatch_cert_free(((SessionItems *)s->fB0->pad90)->primary);
    ssl_dispatch_cert_retain(item);
    ((SessionItems *)s->fB0->pad90)->primary = item;
    item = NULL;
    result = 1;
    goto cleanup;

alert:
    ssl3_send_alert(s, 2, error);
cleanup:
    if (item) ssl_dispatch_cert_free(item);
    if (entries) sk_pop_free(entries, ssl_dispatch_cert_free);
    return result;
}
