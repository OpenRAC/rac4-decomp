#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef s32 (*MessageCompare)(void *, void *);
typedef struct ReceiveMessagePage {
    MessageCompare compare;
    s32 count;
    void **entries;
} ReceiveMessagePage;
typedef struct ReceiveMessagePool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveMessagePool;
typedef struct ReceiveMessageState {
    u8 pad0[0x408];
    u8 messagesActive;
    u8 pad409[3];
    s32 messagesCurrent;
    u8 messagesPending;
    u8 pad411[3];
    s32 messagesStartedAt;
    s32 messagesRevision;
    s32 messagesCapacity;
    ReceiveMessagePage messagesPages[2];
    ReceiveMessagePool *messagesPool;
} ReceiveMessageState;
typedef struct ReceiveMessageReply {
    u8 pad0[0x18];
    s32 status;
    s32 messageId;
    u8 text[0xC8];
    u8 endOfList;
} ReceiveMessageReply;
typedef struct ReceiveMessageRecord {
    u8 pad0[0xC8];
    u8 editable;
} ReceiveMessageRecord;

extern u8 *mp_session;
extern void *placement_new(s32, void *) __attribute__((malloc));
extern void *libc_memset(void *, s32, s32);
extern void text_from_utf8_n_mp(s32, s32, s32);

/* Decode a member's message without edit controls and swap
 * list pages after the final reply. */
void mp_clan_message_received(ReceiveMessageReply *reply) {
    u8 *lobby = mp_session;
    ReceiveMessageState *lists = *(ReceiveMessageState **)(lobby + 0x3C);
    ReceiveMessagePage *incoming;
    ReceiveMessagePage *previous;
    s32 pageIndex;
    s32 one;
    s32 zero;

    if (!lists->messagesActive) {
        return;
    }
    if (lobby[0x1D] != 0) {
        return;
    }
    one = 1;
    zero = 0;
    pageIndex = lists->messagesCurrent == 0 ? one : zero;
    incoming = &lists->messagesPages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->messagesCapacity) {
            ReceiveMessagePool *pool = lists->messagesPool;
            u8 *previous = pool->head;
            u8 *entry;
            if (previous != 0) {
                pool->head = *(u8 **)(previous + pool->linkOffset);
                pool->freeCount--;
            }
            entry = previous;
            if (entry != 0) {
                ReceiveMessageRecord *message = __nw(0xD4, entry);
                s32 i;
                message->editable = 0;
                text_from_utf8_n_mp((s32)message, (s32)reply->text, 0xC8);
                i = incoming->count++;
                incoming->entries[i] = message;
                if (incoming->compare != 0) {
                    s32 parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        void *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (reply->status != 1) {
        if (reply->endOfList != 0) {
            libc_memset(reply, 0, 0xEC);
            reply->endOfList = 1;
        } else {
            libc_memset(reply, 0, 0xEC);
        }
    } else {
        reply->endOfList = 1;
    }
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        s32 k;
        for (k = incoming->count - 1; k > 0; k--) {
            void *swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                s32 position = k;
                void *value = incoming->entries[k];
                s32 child = position * 2 + 1;
                if (child < 0) {
                    do {
                        s32 right = child + 1;
                        if (right < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                child = right;
                            }
                            if (incoming->compare(value, incoming->entries[child]) == 0) {
                                break;
                            }
                            incoming->entries[position] = incoming->entries[child];
                            position = child;
                            child = position * 2 + 1;
                        }
                    } while (child < 0);
                }
                incoming->entries[position] = value;
            }
        }
    }
    previous = 0;
    if (lists->messagesActive && lists->messagesCurrent >= 0) {
        previous = &lists->messagesPages[lists->messagesCurrent];
    }
    if (previous != 0) {
        s32 i;
        for (i = 0; i < previous->count; i++) {
            ReceiveMessagePool *pool = lists->messagesPool;
            u8 *entry = previous->entries[i];
            *(u8 **)(entry + pool->linkOffset) = pool->head;
            pool->head = entry;
            pool->freeCount++;
        }
        previous->count = 0;
    }
    lists->messagesCurrent = pageIndex;
    lists->messagesRevision = lists->messagesStartedAt;
    lists->messagesPending = 0;
}
