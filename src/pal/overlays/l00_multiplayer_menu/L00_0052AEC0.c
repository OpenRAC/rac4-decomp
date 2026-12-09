/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004ECE38.c, func_L39_004EEBC0. */
typedef struct {
    const char *shortName;
    const char *longName;
    s32 id;
    s32 length;
} MenuAlgorithm;

typedef struct {
    s32 type;
    void *value;
} MenuAlgorithmParameter;

typedef struct {
    MenuAlgorithm *algorithm;
    MenuAlgorithmParameter *parameter;
} MenuAlgorithmIdentifier;

typedef struct {
    s32 length;
    s32 type;
    const u8 *data;
    u64 flags;
} MenuDigestValue;

typedef struct {
    MenuAlgorithmIdentifier *identifier;
    MenuDigestValue *digest;
} MenuDigestInfo;

extern MenuAlgorithm *func_L00_0051C858(s32);
extern s32 func_L00_005300C8(MenuDigestInfo *, u8 **);
extern s32 func_L00_005263A8(void *);
extern s32 func_L00_00526C38(s32, u8 *, u8 *, void *, s32);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);
extern void *func_0011A518(void *, s32, u32);

s32 func_L00_0052AEC0(s32 algorithm, const u8 *digestData, u32 digestLength, u8 *output, u32 *written, void *key)
{
    MenuDigestInfo info;
    MenuAlgorithmParameter parameter;
    s32 length, capacity, result = 1;
    u8 *cursor, *buffer;
    MenuAlgorithmIdentifier identifier;
    MenuDigestValue digest;

    info.identifier = &identifier;
    info.identifier->algorithm = func_L00_0051C858(algorithm);
    if (info.identifier->algorithm == NULL) {
        func_L00_004F89C8(4, 0x7E, 0x78, NULL, 0);
        return 0;
    }
    if (info.identifier->algorithm->length == 0) {
        func_L00_004F89C8(4, 0x7E, 0x77, NULL, 0);
        return 0;
    }
    parameter.type = 5;
    parameter.value = NULL;
    info.identifier->parameter = &parameter;
    info.digest = &digest;
    info.digest->data = digestData;
    info.digest->length = digestLength;
    length = func_L00_005300C8(&info, NULL);
    capacity = func_L00_005263A8(key);
    if (length - 1 > capacity) {
        func_L00_004F89C8(4, 0x7E, 0x6F, NULL, 0);
        return 0;
    }
    buffer = func_L00_004FB1D8(capacity + 1);
    if (buffer == NULL) {
        func_L00_004F89C8(4, 0x7E, 0x21, NULL, 0);
        return 0;
    }
    cursor = buffer;
    func_L00_005300C8(&info, &cursor);
    length = func_L00_00526C38(length, buffer, output, key, 1);
    if (length <= 0) {
        result = 0;
    } else {
        *written = length;
    }
    func_0011A518(buffer, 0, capacity + 1);
    func_L00_004FB228(buffer);
    return result;
}
