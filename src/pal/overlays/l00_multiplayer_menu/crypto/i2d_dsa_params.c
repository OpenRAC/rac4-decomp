/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xC];
    s32 fC;
} MenuPart;

typedef struct {
    u8 pad00[0xC];
    MenuPart *parts[3];
} MenuParts;

typedef struct {
    u32 count;
    s32 kind;
    void *buffer;
    u8 pad0C[0x14];
} Work;

extern u32 bn_num_bits_pal(MenuPart *);
extern s32 ASN1_object_size(s32, u32, s32);
extern void ASN1_put_object_pal(u8 **, s32, u32, s32, s32);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);
extern u32 BN_bn2bin_pal(MenuPart *, void *);
extern void i2d_ASN1_INTEGER_pal(Work *, u8 **);

s32 i2d_dsa_params(MenuParts *source, u8 **output)
{
    MenuPart *parts[3];
    Work work;
    u8 *destination;
    MenuPart **part;
    u32 total = 0;
    u32 maximum = 0;
    s32 result = -1;
    s32 capacity;
    s32 mask;
    u32 i;

    if (source == NULL) {
        return 0;
    }
    mask = 0x102;
    parts[0] = source->parts[0];
    parts[1] = source->parts[1];
    parts[2] = source->parts[2];
    part = parts;
    do {
        if (*part != NULL) {
            u32 size = bn_num_bits_pal(*part);
            u32 units = size != 0 ? (size >> 3) + 1 : 0;
            s32 flags = 2;

            if (maximum < units) {
                maximum = units;
            }
            if ((*part)->fC != 0) {
                flags = mask;
            }
            total += ASN1_object_size(0, units, flags);
        }
        part++;
    } while (part < parts + 3);
    capacity = ASN1_object_size(1, total, 0x10);
    if (output == NULL) {
        return capacity;
    }

    destination = *output;
    ASN1_put_object_pal(&destination, 1, total, 0x10, 0);
    work.kind = 2;
    work.buffer = crypto_malloc(maximum + 4);
    if (work.buffer == NULL) {
        ERR_put_error_pal(13, 0xB2, 0x21, NULL, 0);
    } else {
        for (i = 0; i < 3; i++) {
            if (parts[i] != NULL) {
                work.count = BN_bn2bin_pal(parts[i], work.buffer);
                i2d_ASN1_INTEGER_pal(&work, &destination);
            }
        }
        crypto_free(work.buffer);
        result = capacity;
    }
    *output = destination;
    return result;
}
