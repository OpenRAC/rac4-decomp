/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void *libc_memcpy(void *, const void *, u32);
extern void func_00126BD0(s32);
typedef struct {
    s32 value;
} __attribute__((packed)) Word_12A2D0;
typedef struct {
    Word_12A2D0 semaphore;
    Word_12A2D0 operation;
    Word_12A2D0 destination;
    Word_12A2D0 size;
} FileReplyHeader;
typedef struct {
    void *destination;
} __attribute__((packed)) RcvPtr_12A2D0;
typedef struct {
    Word_12A2D0 destination;
    Word_12A2D0 size;
} FileReplyBufferSpan;
typedef struct {
    s32 headSize;
    s32 tailSize;
    u8 *headDestination;
    u8 *tailDestination;
    u8 head[0x40];
    u8 tail[0x40];
} FileReadFragments;
typedef struct {
    u8 bytes[0x144];
} __attribute__((packed)) Dirent_12A2D0;
typedef struct {
    u8 bytes[0x40];
} __attribute__((packed)) Stat_12A2D0;
extern volatile s32 D_001646A0[]; /* volatile: the file reply callback, from the SIF interrupt */
extern u32 D_00164720[];
extern s32 D_00164728[];
extern u8 D_001A87C0[];

/* file_complete: Handle a file completion command. Copy returned data and any operation
 * specific fragments, then release a waiter or retire an asynchronous request. */
void func_0012ABD0(s32 *command)
{
    extern void *libc_memcpy();
    extern void func_00126BD0(s32);
    FileReplyHeader header;
    FileReplyHeader *incoming;
    FileReplyBufferSpan *span;
    union {
        RcvPtr_12A2D0 pointer;
        FileReplyBufferSpan span;
    } target;
    FileReadFragments *edges;
    u8 *packet;
    u8 *buffers;
    u8 *destination;
    u8 *uncached;
    u32 *activeBank = D_00164720;
    s32 bankIndex;
    s32 index;
    s64 result;
    u32 length;
    u32 address;

    bankIndex = D_00164728[0] != 0 ? command[3] : 0;
    *activeBank = bankIndex;
    buffers = D_001A87C0;
    address = (u32)buffers;
    address += (u32)bankIndex * 0x440;
    packet = (u8 *)(address | 0x20000000);
    incoming = (FileReplyHeader *)packet;
    header.semaphore = incoming->semaphore;
    header.operation = incoming->operation;
    header.destination = incoming->destination;
    header.size = incoming->size;
    if (header.semaphore.value >= 0) {
        libc_memcpy((void *)header.destination.value, packet + 0x10, header.size.value);
    }
    switch (header.operation.value) {
    /* Read DMA handles whole cache lines. Copy both edge fragments through cached and
     * uncached addresses. */
    case 2:
        edges = (FileReadFragments *)(packet + 0x14);
        if (edges->headSize > 0) {
            destination = edges->headDestination;
            uncached = (u8 *)((u32)destination | 0x20000000);
            for (index = 0; index < edges->headSize; index++) {
                u8 byte = edges->head[index];
                uncached[index] = byte;
                destination[index] = byte;
            }
        }
        if (edges->tailSize > 0) {
            destination = edges->tailDestination;
            uncached = (u8 *)((u32)destination | 0x20000000);
            for (index = 0; index < edges->tailSize; index++) {
                u8 byte = edges->tail[index];
                uncached[index] = byte;
                destination[index] = byte;
            }
        }
        break;
    case 11:
        if (*(s32 *)header.destination.value > 0) {
            target.pointer = *(RcvPtr_12A2D0 *)(packet + 0x14);
            *(Dirent_12A2D0 *)target.pointer.destination = *(Dirent_12A2D0 *)(packet + 0x18);
        }
        break;
    case 12:
        target.pointer = *(RcvPtr_12A2D0 *)(packet + 0x14);
        *(Stat_12A2D0 *)target.pointer.destination = *(Stat_12A2D0 *)(packet + 0x18);
        break;
    case 23:
    case 25:
    case 26:
        span = (FileReplyBufferSpan *)(packet + 0x14);
        target.span.destination = span->destination;
        target.span.size = span->size;
        length = target.span.size.value;
        if (length > 0x400) {
            target.span.size.value = 0x400;
            length = 0x400;
        }
        libc_memcpy((void *)target.span.destination.value, packet + 0x1C, length);
        break;
    }
    /* A negative semaphore identifies a pending asynchronous request. */
    if (header.semaphore.value < 0) {
        u32 semaphore = 0u - (u32)header.semaphore.value;
        result = (s32)semaphore;
        header.semaphore.value = (s32)semaphore;
        for (index = 0; index < 32; index++) {
            if (((s32 *)D_001646A0)[index] == result) {
                D_001646A0[index] = -1;
                break;
            }
        }
        return;
    }
    func_00126BD0(header.semaphore.value);
}
