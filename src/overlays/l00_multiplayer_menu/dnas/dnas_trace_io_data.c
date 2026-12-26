/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 D_00498D94[];
extern s32 D_00498D98[];
extern u8 dnas_trace_record_82_buffer[];
extern u8 dnas_trace_record_83_buffer[];

/* Appends the bytes a request reads (0x82) or writes (0x83) to one of two 255-byte trace buffers, cut off at the end
 * of the buffer. Returns result as it came; a negative result is not traced. */
long dnas_trace_io_data(void *request, s32 operation, u8 *buffer, s32 length, long parameter, long result)
{
    s32 used;
    s32 i;

    if (result < 0) {
        return result;
    }
    if (operation == 0x82) {
        used = D_00498D94[0];
        if (used < 0xFF) {
            if (used + length < 0xFF) {
                u8 *out = dnas_trace_record_82_buffer + used;
                for (i = 0; i < length; i++) {
                    out[i] = buffer[i];
                }
                D_00498D94[0] += length;
            } else {
                u8 *out = dnas_trace_record_82_buffer + used;
                for (i = 0; i < 0xFF - used; i++) {
                    out[i] = buffer[i];
                }
                D_00498D94[0] = 0xFF;
            }
        }
    } else if (operation == 0x83) {
        used = D_00498D98[0];
        if (used < 0xFF) {
            if (used + length < 0xFF) {
                u8 *out = dnas_trace_record_83_buffer + used;
                for (i = 0; i < length; i++) {
                    out[i] = buffer[i];
                }
                D_00498D98[0] += length;
            } else {
                u8 *out = dnas_trace_record_83_buffer + used;
                for (i = 0; i < 0xFF - used; i++) {
                    out[i] = buffer[i];
                }
                D_00498D98[0] = 0xFF;
            }
        }
    }
    return result;
}
