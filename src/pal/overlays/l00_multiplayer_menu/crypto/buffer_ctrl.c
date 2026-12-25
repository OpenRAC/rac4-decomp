/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "menu_buffered_io.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void func_L00_004F7228(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *func_L00_004FB1D8(s32);
extern void crypto_free(void *);
extern s32 buffer_gets(void *, void *, s32);
extern s32 func_L00_00516C28(void *, s32, s32, s32);
/* The PAL dispatcher forwards the full option and result registers. */
extern s64 func_L00_00517148__pal(void *, s32, s64, s32);
extern void func_L00_00516E90(BufferedMenuIo *);

/* Handles control commands for the buffering filter: reset, pending counts, line count, preload
   of input, buffer resize, flush and duplicate; others go to the next object. */
s64 buffer_ctrl(BufferedMenuIo *io, s32 command, s64 option, void *data)
{
    s64 result = 1;
    MenuIoBuffer *b = io->f20;
    u8 *input;
    u8 *output;
    s32 inputSize, outputSize;
    s32 i, written;

    switch (command) {
    case 1:
        b->fC = b->f10 = 0;
        b->f18 = b->f1C = 0;
        result = func_L00_00517148__pal(io->f24, command, option, (s32)data);
        break;
    case 3:
        result = b->f18;
        break;
    case 116:
        result = 0;
        input = b->f8;
        for (i = b->f10; i < b->fC; i++) {
            if (((char *)input)[i] == '\n') {
                result++;
            }
        }
        break;
    case 13:
        result = b->f18;
        if (result != 0) {
            break;
        }
        result = func_L00_00517148__pal(io->f24, command, option, (s32)data);
        break;
    case 10:
        result = b->fC;
        if (result != 0) {
            break;
        }
        result = func_L00_00517148__pal(io->f24, command, option, (s32)data);
        break;
    case 122:
        if (b->f0 < option) {
            input = func_L00_004FB1D8(option);
            if (input == NULL) {
                goto allocation_error;
            }
            if (b->f8 != NULL) {
                crypto_free(b->f8);
            }
            b->f8 = input;
        }
        b->f10 = 0;
        b->fC = option;
        libc_memcpy(b->f8, data, option);
        result = 1;
        break;
    case 117:
        if (data != NULL) {
            if (*(s32 *)data == 0) {
                inputSize = option;
                outputSize = b->f4;
            } else {
                outputSize = option;
                inputSize = b->f0;
            }
        } else {
            inputSize = outputSize = option;
        }
        input = b->f8;
        output = b->f14;
        if (inputSize > 1024 && inputSize != b->f0) {
            input = func_L00_004FB1D8(option);
            if (input == NULL) {
                goto allocation_error;
            }
        }
        if (outputSize > 1024 && outputSize != b->f4) {
            output = func_L00_004FB1D8(option);
            if (output == NULL) {
                if (input != b->f8) {
                    crypto_free(input);
                }
                goto allocation_error;
            }
        }
        if (b->f8 != input) {
            crypto_free(b->f8);
            b->f8 = input;
            b->f0 = inputSize;
            b->f10 = 0;
            b->fC = 0;
        }
        if (b->f14 != output) {
            crypto_free(b->f14);
            b->f4 = outputSize;
            b->f14 = output;
            b->f1C = b->f18 = 0;
        }
        break;
    case 101:
        func_L00_004F7228(io);
        result = func_L00_00517148__pal(io->f24, command, option, (s32)data);
        func_L00_00516E90(io);
        break;
    case 11:
        if (b->f18 > 0) {
            do {
                func_L00_004F7228(io);
                if (b->f18 <= b->f1C) {
                    break;
                }
                written = buffer_gets(io->f24, b->f14 + b->f1C, b->f18 - b->f1C);
                func_L00_00516E90(io);
                if (written <= 0) {
                    return written;
                }
                b->f1C += written;
            } while (1);
            b->f1C = b->f18 = 0;
        }
        result = func_L00_00517148__pal(io->f24, command, option, (s32)data);
        break;
    case 12:
        if (!func_L00_00516C28(data, 117, b->f0, 0) ||
            !func_L00_00516C28(data, 117, b->f4, 1)) {
            result = 0;
        }
        break;
    default:
        result = func_L00_00517148__pal(io->f24, command, option, (s32)data);
        break;
    }
    return result;

allocation_error:
    ERR_put_error(0x20, 0x6B, 0x21, 0, 0);
    return 0;
}
