#include "common.h"
#include "names/levels.h"

extern s32 func_005545E0();
extern s32 func_00554600();
extern s32 dnas_memory_read_length(s32, s32, void *);
extern s32 dnas_memory_decrypt_file(s32, u32, s32);
extern s32 func_L00_005D9D80(s32, u32);

/* Reads a length-prefixed block from source into the buffer that follows the 8-byte header at header
   and stores the size and a checksum-like word in the header. Returns 0 or a small error code,
   with detail in err. */
s32 mp_record_read_and_unwrap(s32 *header, s32 data, s32 source, s32 capacity, s32 *err) {
    u32 size;
    s32 status = 0;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 t4;

    if (data - (s32)header != 8 || ((u32)header & 3)) {
        *err = 8;
        return 8;
    }
    header[0] = 0;
    t1 = func_005545E0();
    *err = t1;
    if (t1 == 0) {
        u32 m = 0x80000000;
        t2 = dnas_memory_read_length(source, data, &size);
        *err = t2;
        if (t2 & m) {
            status = 2;
        } else if ((u32)(capacity - 8) < size) {
            *err = size;
            status = 7;
        } else {
            t3 = dnas_memory_decrypt_file(source, size, data);
            *err = t3;
            if (t3 & m) {
                status = 3;
            } else {
                header[0] = size;
                header[1] = func_L00_005D9D80(data, size);
                *err = size + 8;
            }
        }
        t4 = func_00554600();
        if (t4 < 0 && status == 0) {
            *err = t4;
            status = 6;
        }
    } else {
        status = 1;
    }
    return status;
}
