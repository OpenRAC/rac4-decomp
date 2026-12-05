#ifndef MENU_BUFFERED_IO_H
#define MENU_BUFFERED_IO_H

#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 *f8;
    s32 fC;
    s32 f10;
    u8 *f14;
    s32 f18;
    s32 f1C;
} MenuIoBuffer;

typedef struct {
    u8 pad00[0x20];
    MenuIoBuffer *f20;
    void *f24;
} BufferedMenuIo;

#endif
