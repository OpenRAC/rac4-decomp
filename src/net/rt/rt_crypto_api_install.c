/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_callbacks[];
extern s32 D_01EB30B8[];
extern s32 rt_crypto_api_table[];
extern s32 dme_find_key_node();
extern s32 rt_md5();
extern s32 rt_md5_prefixed();
extern s32 rt_find_key_entry();
extern s32 rt_sha1();
extern s32 rt_sha1_prefixed();
extern s32 rt_create_key_context();
extern s32 rt_set_context_client();
extern s32 rt_set_entry_key();
extern s32 rt_get_entry_key();
extern s32 rt_set_context_blocks();
extern s32 rt_set_context_cipher();
extern s32 rt_get_context_cipher();
extern s32 rt_set_entry_cipher();
extern s32 rt_get_entry_cipher();
extern s32 rt_compare_entry_key();
extern s32 rt_reset_entry_cipher();
extern s32 rt_copy_key_entry();
extern s32 rt_make_key_check();
extern s32 rt_verify_key_check();
extern s32 rt_remove_key_entry();
extern s32 rt_destroy_key_node();
extern s32 rt_clear_key_group();
extern s32 rt_fill_key_words();
extern s32 rt_encode_packet();
extern s32 rt_encode_entry_packet();
extern s32 rt_decode_packet();
extern s32 rt_decode_entry_packet();
extern s32 rt_add_block();
extern s32 rt_get_shared_key_blocks();

/* Fills the function table at `rt_crypto_api_table` and points `net_callbacks` at it. */
void rt_crypto_api_install(void) {
    rt_crypto_api_table[0x0 / 4] = (s32) dme_find_key_node;
    rt_crypto_api_table[0x4 / 4] = (s32) rt_find_key_entry;
    rt_crypto_api_table[0x8 / 4] = (s32) rt_encode_entry_packet;
    rt_crypto_api_table[0xC / 4] = (s32) rt_decode_entry_packet;
    rt_crypto_api_table[0x10 / 4] = (s32) D_01EB30B8;
    rt_crypto_api_table[0x14 / 4] = (s32) rt_create_key_context;
    rt_crypto_api_table[0x18 / 4] = (s32) rt_set_entry_key;
    rt_crypto_api_table[0x1C / 4] = (s32) rt_get_entry_key;
    rt_crypto_api_table[0x20 / 4] = (s32) rt_set_context_blocks;
    rt_crypto_api_table[0x24 / 4] = (s32) rt_set_context_cipher;
    rt_crypto_api_table[0x28 / 4] = (s32) rt_get_context_cipher;
    rt_crypto_api_table[0x2C / 4] = (s32) rt_set_entry_cipher;
    rt_crypto_api_table[0x30 / 4] = (s32) rt_get_entry_cipher;
    rt_crypto_api_table[0x34 / 4] = (s32) rt_compare_entry_key;
    rt_crypto_api_table[0x38 / 4] = (s32) rt_reset_entry_cipher;
    rt_crypto_api_table[0x3C / 4] = (s32) rt_encode_packet;
    rt_crypto_api_table[0x40 / 4] = (s32) rt_decode_packet;
    rt_crypto_api_table[0x44 / 4] = (s32) rt_copy_key_entry;
    rt_crypto_api_table[0x48 / 4] = (s32) rt_make_key_check;
    rt_crypto_api_table[0x4C / 4] = (s32) rt_verify_key_check;
    rt_crypto_api_table[0x50 / 4] = (s32) rt_remove_key_entry;
    rt_crypto_api_table[0x54 / 4] = (s32) rt_fill_key_words;
    rt_crypto_api_table[0x58 / 4] = (s32) rt_set_context_client;
    rt_crypto_api_table[0x5C / 4] = (s32) rt_destroy_key_node;
    rt_crypto_api_table[0x60 / 4] = (s32) rt_clear_key_group;
    rt_crypto_api_table[0x64 / 4] = (s32) rt_sha1;
    rt_crypto_api_table[0x68 / 4] = (s32) rt_md5;
    rt_crypto_api_table[0x6C / 4] = (s32) rt_sha1_prefixed;
    rt_crypto_api_table[0x70 / 4] = (s32) rt_md5_prefixed;
    rt_crypto_api_table[0x74 / 4] = (s32) rt_add_block;
    rt_crypto_api_table[0x78 / 4] = (s32) rt_get_shared_key_blocks;
    net_callbacks[0] = (s32) rt_crypto_api_table;
}
