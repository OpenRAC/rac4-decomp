/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_callbacks[];
extern s32 D_01EB30B8[];
extern s32 D_1B25C0[];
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
extern s32 func_01EB3CE0();
extern s32 rt_clear_key_group();
extern s32 rt_fill_key_words();
extern s32 rt_encode_packet();
extern s32 rt_encode_entry_packet();
extern s32 rt_decode_packet();
extern s32 func_01EB4778();
extern s32 rt_add_block();
extern s32 func_01EB4A28();

/* Fills the function table at D_1B25C0 and points `net_callbacks` at it. */
void func_01EB2CD0(void) {
    D_1B25C0[0x0 / 4] = (s32) dme_find_key_node;
    D_1B25C0[0x4 / 4] = (s32) rt_find_key_entry;
    D_1B25C0[0x8 / 4] = (s32) rt_encode_entry_packet;
    D_1B25C0[0xC / 4] = (s32) func_01EB4778;
    D_1B25C0[0x10 / 4] = (s32) D_01EB30B8;
    D_1B25C0[0x14 / 4] = (s32) rt_create_key_context;
    D_1B25C0[0x18 / 4] = (s32) rt_set_entry_key;
    D_1B25C0[0x1C / 4] = (s32) rt_get_entry_key;
    D_1B25C0[0x20 / 4] = (s32) rt_set_context_blocks;
    D_1B25C0[0x24 / 4] = (s32) rt_set_context_cipher;
    D_1B25C0[0x28 / 4] = (s32) rt_get_context_cipher;
    D_1B25C0[0x2C / 4] = (s32) rt_set_entry_cipher;
    D_1B25C0[0x30 / 4] = (s32) rt_get_entry_cipher;
    D_1B25C0[0x34 / 4] = (s32) rt_compare_entry_key;
    D_1B25C0[0x38 / 4] = (s32) rt_reset_entry_cipher;
    D_1B25C0[0x3C / 4] = (s32) rt_encode_packet;
    D_1B25C0[0x40 / 4] = (s32) rt_decode_packet;
    D_1B25C0[0x44 / 4] = (s32) rt_copy_key_entry;
    D_1B25C0[0x48 / 4] = (s32) rt_make_key_check;
    D_1B25C0[0x4C / 4] = (s32) rt_verify_key_check;
    D_1B25C0[0x50 / 4] = (s32) rt_remove_key_entry;
    D_1B25C0[0x54 / 4] = (s32) rt_fill_key_words;
    D_1B25C0[0x58 / 4] = (s32) rt_set_context_client;
    D_1B25C0[0x5C / 4] = (s32) func_01EB3CE0;
    D_1B25C0[0x60 / 4] = (s32) rt_clear_key_group;
    D_1B25C0[0x64 / 4] = (s32) rt_sha1;
    D_1B25C0[0x68 / 4] = (s32) rt_md5;
    D_1B25C0[0x6C / 4] = (s32) rt_sha1_prefixed;
    D_1B25C0[0x70 / 4] = (s32) rt_md5_prefixed;
    D_1B25C0[0x74 / 4] = (s32) rt_add_block;
    D_1B25C0[0x78 / 4] = (s32) func_01EB4A28;
    net_callbacks[0] = (s32) D_1B25C0;
}
