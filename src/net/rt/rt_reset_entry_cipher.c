/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[0x14]; u8 *encrypt_cipher; u8 *decrypt_cipher; u8 *control_key; } RtKeyEntryCiphers;
extern s32 dme_find_key_node(s32);
extern RtKeyEntryCiphers *rt_find_key_entry(s32, s32);
extern void *libc_memset(void *, s32, s32);
/* Clears the control key and first cipher state of the entry for ids a and address. The second state
   is cleared only when its pointer is NULL. */
void rt_reset_entry_cipher(s32 id, s32 address) {
    s32 node;
    RtKeyEntryCiphers *entry;
    node = dme_find_key_node(id);
    if (node == 0) {
        return;
    }
    entry = rt_find_key_entry(node, address);
    if (entry == 0) {
        return;
    }
    if (entry->control_key != 0) {
        libc_memset(entry->control_key, 0, 0x40);
    }
    if (entry->encrypt_cipher != 0) {
        libc_memset(entry->encrypt_cipher, 0, 0x10C);
    }
    if (entry->decrypt_cipher == 0) {
        libc_memset(entry->decrypt_cipher, 0, 0x10C);
    }
}
