/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void *libc_memcpy(void *, const void *, u32);
extern void interrupt_signal_sema(s32);
typedef struct {
    s32 value;
} __attribute__((packed)) UnalignedWord;
typedef struct {
    UnalignedWord semaphore;
    UnalignedWord operation;
    UnalignedWord destination;
    UnalignedWord size;
} FileReplyHeader;
typedef struct {
    void *destination;
} __attribute__((packed)) UnalignedPointer;
typedef struct {
    UnalignedWord destination;
    UnalignedWord size;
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
} __attribute__((packed)) DirentBytes;
typedef struct {
    u8 bytes[0x40];
} __attribute__((packed)) StatBytes;
extern volatile s32 fs_pending_reply_slots[]; /* volatile: the file reply callback, from the SIF interrupt */
extern u32 file_completion_active_bank[];
extern s32 file_completion_bank_index_enabled[];
extern u8 file_completion_buffers[];

/* file_complete: Handle a file completion command. Copy returned data and any operation
 * specific fragments, then release a waiter or retire an asynchronous request. */
void file_complete(s32 *command)
{
    extern void *libc_memcpy();
    extern void interrupt_signal_sema(s32);
    FileReplyHeader header;
    FileReplyHeader *incoming;
    FileReplyBufferSpan *span;
    union {
        UnalignedPointer pointer;
        FileReplyBufferSpan span;
    } target;
    FileReadFragments *edges;
    u8 *packet;
    u8 *buffers;
    u8 *destination;
    u8 *uncached;
    u32 *activeBank = file_completion_active_bank;
    s32 bankIndex;
    s32 index;
    s64 result;
    u32 length;
    u32 address;

    bankIndex = file_completion_bank_index_enabled[0] != 0 ? command[3] : 0;
    *activeBank = bankIndex;
    buffers = file_completion_buffers;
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
            target.pointer = *(UnalignedPointer *)(packet + 0x14);
            *(DirentBytes *)target.pointer.destination = *(DirentBytes *)(packet + 0x18);
        }
        break;
    case 12:
        target.pointer = *(UnalignedPointer *)(packet + 0x14);
        *(StatBytes *)target.pointer.destination = *(StatBytes *)(packet + 0x18);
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
            if (((s32 *)fs_pending_reply_slots)[index] == result) {
                fs_pending_reply_slots[index] = -1;
                break;
            }
        }
        return;
    }
    interrupt_signal_sema(header.semaphore.value);
}
