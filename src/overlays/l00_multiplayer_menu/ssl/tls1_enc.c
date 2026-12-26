/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 unk0;
    u32 len;
    s32 unk8;
    u8 *base;
    u8 *cur;
} Buf;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 handle;
} Chan;

typedef union {
    u64 flags;
    u8 bytes[8];
} Flags;

extern s32 libc_memcmp(void *, void *, s32);
extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 func_0051A708(s32);
extern void func_00540840(s32, u8 *, u8 *, s32);
extern s32 func_00540E70(s32);
extern void ERR_put_error(int, int, int, int, int);
extern void ssl3_send_alert(void *, s32, s32);
extern u8 tls1_zero_sequence_bytes[];

/* Encrypts or decrypts the current record in place, adding block padding when sending and
   checking and removing it when receiving. Returns 0 after sending an alert for bad padding. */
s32 tls1_enc(u8 *ssl, s32 is_send) {
    s32 pad;
    Buf *record;
    s32 block_size;
    s64 len;
    s32 total;
    s32 cipher;
    Chan *direction;
    s32 ready;
    s32 fill;
    s32 i;
    s32 last;
    s32 want;

    if (is_send != 0) {
        direction = (Chan *)(ssl + 0x74);
        record = (Buf *)(*(u8 **)(ssl + 0x54) + 0xCC);
    } else {
        direction = (Chan *)(ssl + 0x68);
        record = (Buf *)(*(u8 **)(ssl + 0x54) + 0xB4);
    }
    cipher = direction->handle;
    ready = 0;
    if (cipher != 0) {
        ready = func_00540E70(cipher);
    }
    if (*(s32 *)(ssl + 0xB0) == 0 || cipher == 0 || ready == 0) {
        libc_memcpy(record->base, record->cur, record->len);
        ready = (s32)record->base;
        record->cur = (u8 *)ready;
    } else {
        len = record->len;
        block_size = func_0051A708(cipher);
        if (block_size != 1 && is_send != 0) {
            pad = block_size - (s32)len % block_size;
            fill = pad - 1;
            if (*(u64 *)(ssl + 0x100) & 0x200) {
                if ((*(Flags **)(ssl + 0x54))->flags & 8) {
                    fill = pad;
                }
            }
            for (i = (s32)len; i < (s32)len + pad; i++) {
                record->cur[i] = fill;
            }
            len += pad;
            record->len += pad;
        }
        total = (s32)len;
        func_00540840(cipher, record->base, record->cur, total);
        if (block_size != 1 && is_send == 0) {
            pad = record->base[(s32)(len - 1)];
            last = pad;
            want = pad;
            pad++;
            if (*(u64 *)(ssl + 0x100) & 0x200) {
                if (libc_memcmp(*(u8 **)(ssl + 0x54) + 0xC, tls1_zero_sequence_bytes, 8) == 0 && !(last & 1)) {
                    (*(Flags **)(ssl + 0x54))->flags |= 8;
                }
                if ((*(Flags **)(ssl + 0x54))->flags & 8) {
                    pad--;
                }
            }
            if ((s32)record->len < pad) {
                ERR_put_error(0x14, 0xD3, 0x81, 0, 0);
                ssl3_send_alert(ssl, 2, 0x15);
                return 0;
            }
            for (fill = total - pad; fill < total; fill++) {
                if (record->base[fill] != want) {
                    ERR_put_error(0x14, 0xD3, 0x93, 0, 0);
                    ssl3_send_alert(ssl, 2, 0x15);
                    return 0;
                }
            }
            record->len -= pad;
        }
    }
    return 1;
}
