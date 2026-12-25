#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct CallbackNode {
    void (*callback)(void *);
    void *arg;
    struct CallbackNode *next;
    struct CallbackNode *tail;
} CallbackNode;
extern s32 callback_count;
extern CallbackNode callback_pool[];

/* Appends a record from the fixed pool to the list. */
void callback_list_append(CallbackNode **head, void (*callback)(void *), void *arg)
{
    CallbackNode *record;
    s32 count = callback_count;
    if (count < 256) {
        record = &callback_pool[count];
        callback_count = count + 1;
        record->callback = callback;
        record->arg = arg;
        if (*head)
            (*head)->tail->next = record;
        else
            *head = record;
        (*head)->tail = record;
    }
}
