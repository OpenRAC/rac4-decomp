#include "common.h"
#include "names/resident_data.h"
typedef struct { u8 pad[0x34C]; s32 cursor; s32 pad350; s32 values[7]; } Type1;
extern Type1 main_pad[];
// Returns the previous entry from a seven-element ring.
s32 func_0048F808(Type1 *arg0) {
    if (arg0 != 0) {
        return arg0->values[(arg0->cursor + 6) % 7];
    } else {
        return main_pad->values[(main_pad->cursor + 6) % 7];
    }
}
