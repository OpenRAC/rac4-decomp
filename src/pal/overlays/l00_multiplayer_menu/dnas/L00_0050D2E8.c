/* cflags: @ee296 -O2 -G0 */
/* Adapted from OpenRAC/rac3-decomp d66fd79203489f73636921ae12aec3fbad935f1d,
 * L39_004D0C78.c (004D0FE8/004D10D8) and L39_004D14C8.c (004D1720/004D1810). */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    void *tables[3];
} TableDescriptor;

typedef struct {
    s32 value;
    s32 length;
} ValueDescriptor;

typedef struct PalMethodBuffer PalMethodBuffer;

extern s32 func_L00_005334F0(PalMethodBuffer *);
extern s32 func_L00_00532E50(s32 *);

extern u8 *func_L00_0050CB68(u8 *, u8 *);
extern s32 dnas_init_encrypt(void *, void **, u8 *, u8 *, void *, u8 *, s32 *);
extern s32 dnas_init_decrypt_menu(void *, void **, u8 *, u8 *, void *, u8 *, s32 *);
extern u8 *func_L00_00559B50(u8 *, u8 *);
extern s32 dnas_init_decrypt_mp(void *, void **, u8 *, u8 *, void *, u8 *, s32 *);

extern u8 D_0049E690[];
extern u8 D_004A8258[];

extern TableDescriptor D_004ACF20;
extern u8 D_004ACF30[];
extern u8 D_004ACF38[];

extern TableDescriptor D_004ACF40;
extern u8 D_004ACF50[];
extern u8 D_004ACF58[];

extern TableDescriptor D_004ACFA8;
extern u8 D_004ACFB8[];
extern u8 D_004ACFC0[];

extern TableDescriptor D_004ACFC8;
extern u8 D_004ACFD8[];
extern u8 D_004ACFE0[];

extern TableDescriptor D_004B0C58;
extern u8 D_004B0C68[];
extern u8 D_004B0C70[];

extern TableDescriptor D_004B0C78;
extern u8 D_004B0C88[];
extern u8 D_004B0C90[];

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

s32 func_L00_0050D2E8(void *input, s32 value, s32 *result)
{
    TableDescriptor descriptor;
    ValueDescriptor data;
    u8 left[8];
    u8 right[8];
    u8 *leftKey;
    u8 *rightKey;

    descriptor = D_004ACF20;
    __builtin_memcpy(left, D_004ACF30, sizeof(left));
    __builtin_memcpy(right, D_004ACF38, sizeof(right));
    data.value = value;
    data.length = sizeof(left);
    leftKey = func_L00_0050CB68(D_0049E690, left);
    rightKey = func_L00_0050CB68(D_0049E690, right);
    return dnas_init_encrypt(input, descriptor.tables, leftKey, rightKey,
                            &data, (u8 *)func_L00_005334F0, result);
}

s32 func_L00_0050D3D8(const u8 *first, const u8 *second, const u8 *third, s32 *result)
{
    TableDescriptor descriptor;
    u8 buffer[24];
    u8 left[8];
    u8 right[8];
    s32 length;
    u8 *leftKey;
    u8 *rightKey;
    s32 status;

    descriptor = D_004ACF40;
    __builtin_memcpy(left, D_004ACF50, sizeof(left));
    __builtin_memcpy(right, D_004ACF58, sizeof(right));
    copy_block(buffer, first, sizeof(left));
    copy_block(buffer + 8, second, sizeof(left));
    copy_block(buffer + 16, third, sizeof(left));
    length = sizeof(left);
    leftKey = func_L00_0050CB68(D_0049E690, left);
    rightKey = func_L00_0050CB68(D_0049E690, right);
    status = dnas_init_encrypt(buffer, descriptor.tables, leftKey, rightKey,
                             &length, (u8 *)func_L00_00532E50, result);
    clear_buffer(buffer, sizeof(buffer));
    return status;
}

s32 func_L00_0050DA20(void *input, s32 value, s32 *result)
{
    TableDescriptor descriptor;
    ValueDescriptor data;
    u8 left[8];
    u8 right[8];
    u8 *leftKey;
    u8 *rightKey;

    descriptor = D_004ACFA8;
    __builtin_memcpy(left, D_004ACFB8, sizeof(left));
    __builtin_memcpy(right, D_004ACFC0, sizeof(right));
    data.value = value;
    data.length = sizeof(left);
    leftKey = func_L00_0050CB68(D_0049E690, left);
    rightKey = func_L00_0050CB68(D_0049E690, right);
    return dnas_init_decrypt_menu(input, descriptor.tables, leftKey, rightKey,
                            &data, (u8 *)func_L00_005334F0, result);
}

s32 func_L00_0050DB10(const u8 *first, const u8 *second, const u8 *third, s32 *result)
{
    TableDescriptor descriptor;
    u8 buffer[24];
    u8 left[8];
    u8 right[8];
    s32 length;
    u8 *leftKey;
    u8 *rightKey;
    s32 status;

    descriptor = D_004ACFC8;
    __builtin_memcpy(left, D_004ACFD8, sizeof(left));
    __builtin_memcpy(right, D_004ACFE0, sizeof(right));
    copy_block(buffer, first, sizeof(left));
    copy_block(buffer + 8, second, sizeof(left));
    copy_block(buffer + 16, third, sizeof(left));
    length = sizeof(left);
    leftKey = func_L00_0050CB68(D_0049E690, left);
    rightKey = func_L00_0050CB68(D_0049E690, right);
    status = dnas_init_decrypt_menu(buffer, descriptor.tables, leftKey, rightKey,
                             &length, (u8 *)func_L00_00532E50, result);
    clear_buffer(buffer, sizeof(buffer));
    return status;
}

s32 func_L00_0055A860__pal(void *input, s32 value, s32 *result)
{
    TableDescriptor descriptor;
    ValueDescriptor data;
    u8 left[8];
    u8 right[8];
    u8 *leftKey;
    u8 *rightKey;

    descriptor = D_004B0C58;
    __builtin_memcpy(left, D_004B0C68, sizeof(left));
    __builtin_memcpy(right, D_004B0C70, sizeof(right));
    data.value = value;
    data.length = sizeof(left);
    leftKey = func_L00_00559B50(D_004A8258, left);
    rightKey = func_L00_00559B50(D_004A8258, right);
    return dnas_init_decrypt_mp(input, descriptor.tables, leftKey, rightKey,
                            &data, (u8 *)func_L00_005334F0, result);
}

s32 func_L00_0055A950(const u8 *first, const u8 *second, const u8 *third, s32 *result)
{
    TableDescriptor descriptor;
    u8 buffer[24];
    u8 left[8];
    u8 right[8];
    s32 length;
    u8 *leftKey;
    u8 *rightKey;
    s32 status;

    descriptor = D_004B0C78;
    __builtin_memcpy(left, D_004B0C88, sizeof(left));
    __builtin_memcpy(right, D_004B0C90, sizeof(right));
    copy_block(buffer, first, sizeof(left));
    copy_block(buffer + 8, second, sizeof(left));
    copy_block(buffer + 16, third, sizeof(left));
    length = sizeof(left);
    leftKey = func_L00_00559B50(D_004A8258, left);
    rightKey = func_L00_00559B50(D_004A8258, right);
    status = dnas_init_decrypt_mp(buffer, descriptor.tables, leftKey, rightKey,
                             &length, (u8 *)func_L00_00532E50, result);
    clear_buffer(buffer, sizeof(buffer));
    return status;
}
