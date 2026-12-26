/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void *dme_find_key_node(s32 id);
extern void rt_seeded_rc4_init(s32 arg0, s32 arg1, s32 arg2);
extern void rt_stream_cipher_decrypt(s32 arg0, s32 arg1, s32 arg2);
extern u32 rt_transform_blocks(s32 a, s32 b, u8 *src, u8 *dst, u32 len);
extern s32 rt_key_bytes_empty(s32 arg0);
extern void *rt_find_key_entry(void *l, u32 key);
extern void rt_sha1(const void *a,s32 b,void *c,s32 d);
extern void rt_add_block(u8 *arg0, u8 *arg1);
extern void rt_get_shared_key_blocks(void *arg0, void *arg1);

typedef struct RtDecodeKeys {
    u8 pad0[0x18];
    s32 entry_decrypt_cipher;
    s32 f1C;
    s32 node_exponent;
    u8 pad24[4];
    s32 node_decrypt_cipher;
    s32 node_key;
} RtDecodeKeys;

/* Decrypts size bytes at data in place with the key kind named by the top three bits of the
   header arg2, for node arg0 and address arg1, and checks the digest. Returns 0, -1 when no key
   fits or -2 on a digest mismatch. */
s32 rt_decode_packet(s32 id, RtDecodeKeys *address, u32 header, u8 *data, s32 size)
{
    RtDecodeKeys *node;
    s32 status;
    s32 ret;
    s32 digest;
    u32 a1;
    u32 v1;
    u8 buf0[0x40];
    u8 buf1[0x40];
    u8 buf2[0x40];
    u8 buf3[0x40];

    status = 0;
    node = dme_find_key_node(id);
    digest = 0;
    ret = -1;
    if (node != NULL) {
        switch (header & 0xE0000000) {
        case 0xE0000000:
            rt_transform_blocks(node->f1C, node->node_exponent, data, data, size);
            break;
        case 0x80000000:
            rt_get_shared_key_blocks(buf0, buf1);
            rt_transform_blocks((s32)buf0, (s32)buf1, data, data, size);
            break;
        case 0x60000000:
            address = (RtDecodeKeys *)rt_find_key_entry(node, (u32)address);
            if (address != NULL && rt_key_bytes_empty(address->f1C) == 0) {
                rt_seeded_rc4_init(address->entry_decrypt_cipher, address->f1C, header);
                rt_stream_cipher_decrypt(address->entry_decrypt_cipher, (s32)data, size);
            } else {
                status = -1;
            }
            break;
        case 0x20000000:
            if (rt_key_bytes_empty(node->node_key) == 0) {
                rt_seeded_rc4_init(node->node_decrypt_cipher, node->node_key, header);
                rt_stream_cipher_decrypt(node->node_decrypt_cipher, (s32)data, size);
            } else {
                status = -1;
            }
            break;
        case 0:
            break;
        case 0x40000000:
        default:
            status = -1;
            break;
        }
        if (size != 0 && status == 0) {
            rt_sha1(data, size, &digest, 4);
            v1 = ((u32)digest & 0x1FFFFFFF) | (header & 0xE0000000);
            digest = v1;
            if (header != v1) {
                a1 = header & 0xE0000000;
                if (a1 == 0xE0000000 || a1 == 0x80000000) {
                    if (a1 == 0x80000000) {
                        rt_get_shared_key_blocks(buf2, buf3);
                        rt_add_block(data, buf2);
                    } else {
                        rt_add_block(data, (u8 *)node->f1C);
                    }
                    rt_sha1(data, size, &digest, 4);
                    v1 = ((u32)digest & 0x1FFFFFFF) | (header & 0xE0000000);
                    digest = v1;
                }
            }
            if ((header ^ v1) != 0) {
                status = -2;
            }
        }
        ret = status;
    }
    return ret;
}
