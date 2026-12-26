/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "menu_buffered_io.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void func_L00_004F7228(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern s32 buffer_gets(void *, void *, s32);
extern s32 func_L00_00516C28(void *, s32, s32, s32);
/* The PAL dispatcher forwards the full option and result registers. */
extern s64 bio_ctrl_pal(void *, s32, s64, s32);
extern void func_L00_00516E90(BufferedMenuIo *);

/* Handles control commands for the buffering filter: reset, pending counts, line count, preload
   of input, buffer resize, flush and duplicate; others go to the next object. */
s64 buffer_ctrl(BufferedMenuIo *io, s32 command, s64 option, void *data)
{
    s64 result = 1;
    MenuIoBuffer *b = io->buffer_state;
    u8 *input;
    u8 *output;
    s32 inputSize, outputSize;
    s32 i, written;

    switch (command) {
    case 1:
        b->input_length = b->input_offset = 0;
        b->output_length = b->output_offset = 0;
        result = bio_ctrl_pal(io->next, command, option, (s32)data);
        break;
    case 3:
        result = b->output_length;
        break;
    case 116:
        result = 0;
        input = b->input_data;
        for (i = b->input_offset; i < b->input_length; i++) {
            if (((char *)input)[i] == '\n') {
                result++;
            }
        }
        break;
    case 13:
        result = b->output_length;
        if (result != 0) {
            break;
        }
        result = bio_ctrl_pal(io->next, command, option, (s32)data);
        break;
    case 10:
        result = b->input_length;
        if (result != 0) {
            break;
        }
        result = bio_ctrl_pal(io->next, command, option, (s32)data);
        break;
    case 122:
        if (b->input_size < option) {
            input = crypto_malloc(option);
            if (input == NULL) {
                goto allocation_error;
            }
            if (b->input_data != NULL) {
                crypto_free(b->input_data);
            }
            b->input_data = input;
        }
        b->input_offset = 0;
        b->input_length = option;
        libc_memcpy(b->input_data, data, option);
        result = 1;
        break;
    case 117:
        if (data != NULL) {
            if (*(s32 *)data == 0) {
                inputSize = option;
                outputSize = b->output_size;
            } else {
                outputSize = option;
                inputSize = b->input_size;
            }
        } else {
            inputSize = outputSize = option;
        }
        input = b->input_data;
        output = b->output_data;
        if (inputSize > 1024 && inputSize != b->input_size) {
            input = crypto_malloc(option);
            if (input == NULL) {
                goto allocation_error;
            }
        }
        if (outputSize > 1024 && outputSize != b->output_size) {
            output = crypto_malloc(option);
            if (output == NULL) {
                if (input != b->input_data) {
                    crypto_free(input);
                }
                goto allocation_error;
            }
        }
        if (b->input_data != input) {
            crypto_free(b->input_data);
            b->input_data = input;
            b->input_size = inputSize;
            b->input_offset = 0;
            b->input_length = 0;
        }
        if (b->output_data != output) {
            crypto_free(b->output_data);
            b->output_size = outputSize;
            b->output_data = output;
            b->output_offset = b->output_length = 0;
        }
        break;
    case 101:
        func_L00_004F7228(io);
        result = bio_ctrl_pal(io->next, command, option, (s32)data);
        func_L00_00516E90(io);
        break;
    case 11:
        if (b->output_length > 0) {
            do {
                func_L00_004F7228(io);
                if (b->output_length <= b->output_offset) {
                    break;
                }
                written = buffer_gets(io->next, b->output_data + b->output_offset, b->output_length - b->output_offset);
                func_L00_00516E90(io);
                if (written <= 0) {
                    return written;
                }
                b->output_offset += written;
            } while (1);
            b->output_offset = b->output_length = 0;
        }
        result = bio_ctrl_pal(io->next, command, option, (s32)data);
        break;
    case 12:
        if (!func_L00_00516C28(data, 117, b->input_size, 0) ||
            !func_L00_00516C28(data, 117, b->output_size, 1)) {
            result = 0;
        }
        break;
    default:
        result = bio_ctrl_pal(io->next, command, option, (s32)data);
        break;
    }
    return result;

allocation_error:
    ERR_put_error(0x20, 0x6B, 0x21, 0, 0);
    return 0;
}
