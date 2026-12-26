/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    void *entries[3];
} TransferTables;

typedef struct {
    u8 bytes[8];
} TransferKey;

extern u8 dnas_provider_id_mask[];
extern const TransferTables dnas_des_decrypt_tables;
extern const TransferKey dnas_des_decrypt_provider_key;
extern const TransferKey dnas_des_decrypt_mode_key;
extern u8 *dnas_mix_identifier(u8 *mask, u8 *key);
extern s32 des_parity_key_type_get(void **out);
extern s32 dnas_init_decrypt(const void *argument, void *tables, u8 *provider, u8 *mode, s32 *length, s32 (*key_type)(void **), void **record);

/* Unmasks the provider and mode keys and sets up a transfer record with them and an 8-byte length. */
s32 dnas_init_des_decrypt(const void *argument, void **record)
{
    TransferTables tables = dnas_des_decrypt_tables;
    TransferKey provider_key = dnas_des_decrypt_provider_key;
    TransferKey mode_key = dnas_des_decrypt_mode_key;
    s32 length = 8;
    u8 *provider = dnas_mix_identifier(dnas_provider_id_mask, provider_key.bytes);
    u8 *mode = dnas_mix_identifier(dnas_provider_id_mask, mode_key.bytes);

    return dnas_init_decrypt(argument, &tables, provider, mode, &length, des_parity_key_type_get, record);
}
