/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern u8 dnas_provider_id_mask[];
extern const MenuTransferTables dnas_des_decrypt_tables;
extern const MenuTransferKey dnas_des_decrypt_provider_key;
extern const MenuTransferKey dnas_des_decrypt_mode_key;
extern s32 des_parity_key_type_get(const MenuTransferDescriptor **);

/* Prepare the two byte inputs and forward the initialized record. */
s32 dnas_init_des_decrypt(const void *argument, Request **record)
{
    MenuTransferTables seed = dnas_des_decrypt_tables;
    MenuTransferKey first = dnas_des_decrypt_provider_key;
    MenuTransferKey second = dnas_des_decrypt_mode_key;
    s32 length = 8;
    u8 *left = dnas_mix_identifier(dnas_provider_id_mask, first.bytes);
    u8 *right = dnas_mix_identifier(dnas_provider_id_mask, second.bytes);

    return dnas_init_decrypt(argument, seed.entries, left, (s32)right, &length, des_parity_key_type_get, record);
}
