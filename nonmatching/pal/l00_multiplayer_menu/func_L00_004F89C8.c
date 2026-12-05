/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* Not matching yet. SIZE ours 436 / disc 440.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_004F89C8 nonmatching/pal/l00_multiplayer_menu/func_L00_004F89C8.c --diff
 */
#include "common.h"

typedef struct {
    u64 key;
    u64 codes[16];
    void *payloads[16];
    u32 flags[16];
    const char *names[16];
    s32 metadata[16];
    s32 head;
    s32 tail;
} DiagnosticRing;

extern DiagnosticRing *func_L00_004F8BB0(void);
extern void func_L00_004FB228(void *);

void func_L00_004F89C8(s32 group, s32 code, s32 detail, const char *path, s32 metadata)
{
    DiagnosticRing *ring;
    s32 i;
    void *payload;
    void **payloads;
    u32 *flags;

    if (path != NULL) {
        const char *basename = path;

        i = 0;
        if (path[0] != '\0') {
            do {
                if (path[i] == '/') {
                    basename = path + i + 1;
                }
                i++;
            } while (path[i] != '\0');
        }
        path = basename;
    }

    group &= 0xFF;
    code &= 0xFFF;
    detail &= 0xFFF;
    ring = func_L00_004F8BB0();
    ring->head = (ring->head + 1) % 16;
    if (ring->head == ring->tail) {
        ring->tail = (ring->tail + 1) % 16;
    }

    ring->codes[ring->head] = ((u64)group << 24) | ((u64)code << 12) | detail;
    ring->names[ring->head] = path;
    ring->metadata[ring->head] = metadata;
    payloads = ring->payloads;
    flags = ring->flags;
    i = ring->head;
    payload = payloads[i];
    if (payload != NULL && (flags[i] & 1)) {
        func_L00_004FB228(payload);
        payloads[ring->head] = NULL;
        i = ring->head;
    }
    flags[i] = 0;
}
