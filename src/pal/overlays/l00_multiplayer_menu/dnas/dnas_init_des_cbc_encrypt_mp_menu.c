/* cflags: @ee296 -O2 -G0 */
/* Adapted from OpenRAC/rac3-decomp d66fd79203489f73636921ae12aec3fbad935f1d,
 * L39_004D0C78.c (004D0FE8/004D10D8) and L39_004D14C8.c (004D1720/004D1810). */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    void *tables[3];
} TableDescriptor;

typedef struct {
    s32 value;
    s32 length;
} ValueDescriptor;

typedef struct PalMethodBuffer PalMethodBuffer;

extern s32 crypto_get_single_key_param_methods(PalMethodBuffer *);
extern s32 crypto_get_triple_key_param_methods(s32 *);

extern u8 *dnas_mix_identifier_mp_menu(u8 *, u8 *);
extern s32 dnas_init_encrypt(void *, void **, u8 *, u8 *, void *, u8 *, s32 *);
extern s32 dnas_init_decrypt_menu(void *, void **, u8 *, u8 *, void *, u8 *, s32 *);
extern u8 *dnas_mix_identifier_mp_menu_2(u8 *, u8 *);
extern s32 dnas_init_decrypt_mp(void *, void **, u8 *, u8 *, void *, u8 *, s32 *);

extern u8 dnas_identifier_mask_mp_menu[];
extern u8 dnas_identifier_mask_mp[];

extern TableDescriptor dnas_des_cbc_encrypt_algorithm;
extern u8 dnas_des_cbc_encrypt_provider_id[];
extern u8 dnas_des_cbc_encrypt_mode_id[];

extern TableDescriptor dnas_triple_cbc_encrypt_algorithm;
extern u8 dnas_triple_cbc_encrypt_provider_id[];
extern u8 dnas_triple_cbc_encrypt_mode_id[];

extern TableDescriptor dnas_des_cbc_decrypt_algorithm;
extern u8 dnas_des_cbc_decrypt_provider_id[];
extern u8 dnas_des_cbc_decrypt_mode_id[];

extern TableDescriptor dnas_triple_cbc_decrypt_algorithm;
extern u8 dnas_triple_cbc_decrypt_provider_id[];
extern u8 dnas_triple_cbc_decrypt_mode_id[];

extern TableDescriptor dnas_cbc_decrypt_algorithm_mp;
extern u8 dnas_cbc_decrypt_provider_name_mp[];
extern u8 dnas_cbc_decrypt_mode_name_mp[];

extern TableDescriptor dnas_triple_decrypt_algorithm_mp;
extern u8 dnas_triple_decrypt_provider_name_mp[];
extern u8 dnas_triple_decrypt_mode_name_mp[];

static inline void copy_block(u8 *dst, const u8 *src, s32 length)
{
    s32 i;

    for (i = 0; i < length; i++)
        dst[i] = src[i];
}

static inline void clear_buffer(u8 *buffer, s32 length)
{
    u8 *end = buffer + length - 1;
    s32 i;

    for (i = 0; i < length; i++)
        *end-- = 0;
}

s32 dnas_init_des_cbc_encrypt_mp_menu(void *input, s32 value, s32 *result)
{
    TableDescriptor descriptor;
    ValueDescriptor data;
    u8 left[8];
    u8 right[8];
    u8 *leftKey;
    u8 *rightKey;

    descriptor = dnas_des_cbc_encrypt_algorithm;
    __builtin_memcpy(left, dnas_des_cbc_encrypt_provider_id, sizeof(left));
    __builtin_memcpy(right, dnas_des_cbc_encrypt_mode_id, sizeof(right));
    data.value = value;
    data.length = sizeof(left);
    leftKey = dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, left);
    rightKey = dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, right);
    return dnas_init_encrypt(input, descriptor.tables, leftKey, rightKey,
                            &data, (u8 *)crypto_get_single_key_param_methods, result);
}

s32 dnas_init_three_key_cbc_encrypt_mp_menu(const u8 *first, const u8 *second, const u8 *third, s32 *result)
{
    TableDescriptor descriptor;
    u8 buffer[24];
    u8 left[8];
    u8 right[8];
    s32 length;
    u8 *leftKey;
    u8 *rightKey;
    s32 status;

    descriptor = dnas_triple_cbc_encrypt_algorithm;
    __builtin_memcpy(left, dnas_triple_cbc_encrypt_provider_id, sizeof(left));
    __builtin_memcpy(right, dnas_triple_cbc_encrypt_mode_id, sizeof(right));
    copy_block(buffer, first, sizeof(left));
    copy_block(buffer + 8, second, sizeof(left));
    copy_block(buffer + 16, third, sizeof(left));
    length = sizeof(left);
    leftKey = dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, left);
    rightKey = dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, right);
    status = dnas_init_encrypt(buffer, descriptor.tables, leftKey, rightKey,
                             &length, (u8 *)crypto_get_triple_key_param_methods, result);
    clear_buffer(buffer, sizeof(buffer));
    return status;
}

s32 dnas_init_des_cbc_decrypt_mp_menu(void *input, s32 value, s32 *result)
{
    TableDescriptor descriptor;
    ValueDescriptor data;
    u8 left[8];
    u8 right[8];
    u8 *leftKey;
    u8 *rightKey;

    descriptor = dnas_des_cbc_decrypt_algorithm;
    __builtin_memcpy(left, dnas_des_cbc_decrypt_provider_id, sizeof(left));
    __builtin_memcpy(right, dnas_des_cbc_decrypt_mode_id, sizeof(right));
    data.value = value;
    data.length = sizeof(left);
    leftKey = dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, left);
    rightKey = dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, right);
    return dnas_init_decrypt_menu(input, descriptor.tables, leftKey, rightKey,
                            &data, (u8 *)crypto_get_single_key_param_methods, result);
}

s32 dnas_init_three_key_cbc_decrypt_mp_menu(const u8 *first, const u8 *second, const u8 *third, s32 *result)
{
    TableDescriptor descriptor;
    u8 buffer[24];
    u8 left[8];
    u8 right[8];
    s32 length;
    u8 *leftKey;
    u8 *rightKey;
    s32 status;

    descriptor = dnas_triple_cbc_decrypt_algorithm;
    __builtin_memcpy(left, dnas_triple_cbc_decrypt_provider_id, sizeof(left));
    __builtin_memcpy(right, dnas_triple_cbc_decrypt_mode_id, sizeof(right));
    copy_block(buffer, first, sizeof(left));
    copy_block(buffer + 8, second, sizeof(left));
    copy_block(buffer + 16, third, sizeof(left));
    length = sizeof(left);
    leftKey = dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, left);
    rightKey = dnas_mix_identifier_mp_menu(dnas_identifier_mask_mp_menu, right);
    status = dnas_init_decrypt_menu(buffer, descriptor.tables, leftKey, rightKey,
                             &length, (u8 *)crypto_get_triple_key_param_methods, result);
    clear_buffer(buffer, sizeof(buffer));
    return status;
}

s32 dnas_init_cbc_decrypt_mp(void *input, s32 value, s32 *result)
{
    TableDescriptor descriptor;
    ValueDescriptor data;
    u8 left[8];
    u8 right[8];
    u8 *leftKey;
    u8 *rightKey;

    descriptor = dnas_cbc_decrypt_algorithm_mp;
    __builtin_memcpy(left, dnas_cbc_decrypt_provider_name_mp, sizeof(left));
    __builtin_memcpy(right, dnas_cbc_decrypt_mode_name_mp, sizeof(right));
    data.value = value;
    data.length = sizeof(left);
    leftKey = dnas_mix_identifier_mp_menu_2(dnas_identifier_mask_mp, left);
    rightKey = dnas_mix_identifier_mp_menu_2(dnas_identifier_mask_mp, right);
    return dnas_init_decrypt_mp(input, descriptor.tables, leftKey, rightKey,
                            &data, (u8 *)crypto_get_single_key_param_methods, result);
}

s32 dnas_init_triple_decrypt_mp(const u8 *first, const u8 *second, const u8 *third, s32 *result)
{
    TableDescriptor descriptor;
    u8 buffer[24];
    u8 left[8];
    u8 right[8];
    s32 length;
    u8 *leftKey;
    u8 *rightKey;
    s32 status;

    descriptor = dnas_triple_decrypt_algorithm_mp;
    __builtin_memcpy(left, dnas_triple_decrypt_provider_name_mp, sizeof(left));
    __builtin_memcpy(right, dnas_triple_decrypt_mode_name_mp, sizeof(right));
    copy_block(buffer, first, sizeof(left));
    copy_block(buffer + 8, second, sizeof(left));
    copy_block(buffer + 16, third, sizeof(left));
    length = sizeof(left);
    leftKey = dnas_mix_identifier_mp_menu_2(dnas_identifier_mask_mp, left);
    rightKey = dnas_mix_identifier_mp_menu_2(dnas_identifier_mask_mp, right);
    status = dnas_init_decrypt_mp(buffer, descriptor.tables, leftKey, rightKey,
                             &length, (u8 *)crypto_get_triple_key_param_methods, result);
    clear_buffer(buffer, sizeof(buffer));
    return status;
}
