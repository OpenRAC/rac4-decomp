/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    void *f00;
    void *f04;
    s32 references;
    u32 length;
    u8 *data;
    u32 flags;
} PalMenuSharedObject;

typedef struct {
    u8 pad00[4];
    PalMenuSharedObject *shared;
} PalMenuObject;

typedef struct {
    s32 type;
    u8 pad04[8];
    void *data;
} PalMenuTypedResource;

typedef struct {
    u8 pad00[0xC];
    void *f0C;
    void *f10;
    void *f14;
} PalMenuResourceData;

extern void rsa_free(void *data);
extern void dsa_free(void *data);
extern void dh_free(void *data);
extern void *libc_memset(void *buffer, s32 value, u32 size);

extern s32 ASN1_object_size(s32, u32, s32);
extern void func_L00_00536308(u8 **, s32, u32, s32, s32);
extern void *libc_memcpy(void *, const void *, u32);

/* Frees the parts of an ASN.1 object that its flags mark as dynamic: the two names, the data and
   the object itself. */
void func_L00_00535D98(PalMenuSharedObject *object)
{
    if (object == NULL) {
        return;
    }
    if (object->flags & 4) {
        if (object->f00 != NULL) {
            crypto_free(object->f00);
        }
        if (object->f04 != NULL) {
            crypto_free(object->f04);
        }
        object->f04 = NULL;
        object->f00 = NULL;
    }
    if (object->flags & 8) {
        if (object->data != NULL) {
            crypto_free(object->data);
        }
        object->data = NULL;
        object->length = 0;
    }
    if (object->flags & 1) {
        crypto_free(object);
    }
}

/* Frees the object once its last index entry is released, then frees the entry. */
void obj_release_added_entry(PalMenuObject *object)
{
    if (--object->shared->references == 0) {
        func_L00_00535D98(object->shared);
    }
    crypto_free(object);
}

/* Returns 1 if a DSA key lacks p, q or g, else 0. */
s32 evp_pkey_missing_parameters(PalMenuTypedResource *pkey)
{
    if (pkey->type == 0x74) {
        PalMenuResourceData *data = pkey->data;
        if (data->f0C == NULL || data->f10 == NULL || data->f14 == NULL) {
            return 1;
        }
    }
    return 0;
}

/* Calls the RSA, DSA or DH destructor matching the key's type. */
void evp_pkey_free_data(PalMenuTypedResource *pkey)
{
    switch (pkey->type) {
    case 6:
    case 0x13:
        rsa_free(pkey->data);
        break;
    case 0x42:
    case 0x46:
    case 0x71:
    case 0x74:
        dsa_free(pkey->data);
        break;
    case 0x1C:
        dh_free(pkey->data);
        break;
    }
}

/* Zero-fills a 0x18-byte attribute record. */
void func_L00_00520868(void *attr)
{
    libc_memset(attr, 0, 0x18);
}

/* Encodes an OBJECT IDENTIFIER (tag 6) from its stored content bytes. With a null `pp` returns
   the size of the encoding, otherwise writes it and returns the content length. */
s32 i2d_ASN1_OBJECT(PalMenuSharedObject *object, u8 **destination)
{
    u8 *buffer;
    if (object == NULL || object->data == NULL) {
        return 0;
    }
    if (destination == NULL) {
        return ASN1_object_size(0, object->length, 6);
    }
    buffer = *destination;
    func_L00_00536308(&buffer, 0, object->length, 6, 0);
    libc_memcpy(buffer, object->data, object->length);
    buffer += object->length;
    *destination = buffer;
    return object->length;
}
