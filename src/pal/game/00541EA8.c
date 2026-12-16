#include "common.h"

typedef struct {
    u8 pad00[0x18];
    s32 f18;
} Record;

s32 func_00541EA8(Record *record) {
    return record->f18;
}
