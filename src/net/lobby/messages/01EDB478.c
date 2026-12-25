/* cflags: @ee296 -O2 -G0 */
#include "common.h"

// Checks the record at header through the helper calls and, for mode 2, stores the sum of two fields into stream.
extern s32 func_01EAA130();
extern s32 func_01EAA218(s32 op, u8 *p, u8 *data);

/* Serializes the kind byte at +0x30 and the fields that kind carries. When reading (mode 2),
   sets the stream end from the length. Returns 0, -10 or -21. */
s32 func_01EDB478(s32 mode, u8 *stream, u8 *header) {
    u8 *temp_s3;

    temp_s3 = header + 0x30;
    if (func_01EAA218(mode, stream, temp_s3) == 0) {
        return -0xA;
    }
    if (temp_s3[0] != 0) {
        if (func_01EAA130(mode, stream, header + 0x34, 4) == 0) {
            return -0x15;
        }
        if (func_01EAA130(mode, stream, header + 0x38, 4) == 0) {
            return -0x15;
        }
        if (temp_s3[0] >= 2) {
            if (func_01EAA130(mode, stream, header + 0x3C, 4) == 0) {
                return -0x15;
            }
        }
        if (header[0x30] == 4) {
            if (func_01EAA130(mode, stream, header + 0x44, 4) == 0) {
                return -0x15;
            }
            if (func_01EAA130(mode, stream, header + 0x40, 4) == 0) {
                return -0x15;
            }
            if (func_01EAA130(mode, stream, header + 0x48, 4) == 0) {
                return -0x15;
            }
        }
    }
    if (mode == 2) {
        *(s32 *)(stream + 4) = *(s32 *)(stream + 8) + *(s32 *)(header + 0x2C);
    }
    return 0;
}
