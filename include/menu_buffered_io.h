#ifndef MENU_BUFFERED_IO_H
#define MENU_BUFFERED_IO_H

#include "common.h"

typedef struct {
    s32 input_size;
    s32 output_size;
    u8 *input_data;
    s32 input_length;
    s32 input_offset;
    u8 *output_data;
    s32 output_length;
    s32 output_offset;
} MenuIoBuffer;

typedef struct {
    u8 pad00[0x20];
    MenuIoBuffer *buffer_state;
    void *next;
} BufferedMenuIo;

#endif
