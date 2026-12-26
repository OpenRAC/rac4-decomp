/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct SslSessionNode {
    u8 pad0[0x28];
    struct SslSessionNode *session_list_head;
    struct SslSessionNode *session_list_tail;
    u8 pad30[0x94];
    struct SslSessionNode *prev;
    struct SslSessionNode *next;
} SslSessionNode;
extern void ssl_session_list_remove(SslSessionNode *, SslSessionNode *);

/* Insert the node at the head of the list. */
void ssl_session_list_add(SslSessionNode *arg0, SslSessionNode *arg1)
{
    SslSessionNode *first;
    if (arg1->next && arg1->prev)
        ssl_session_list_remove(arg0, arg1);
    first = arg0->session_list_head;
    if (first == NULL) {
        arg0->session_list_head = arg1;
        arg0->session_list_tail = arg1;
        arg1->prev = (SslSessionNode *)&arg0->session_list_head;
        arg1->next = (SslSessionNode *)&arg0->session_list_tail;
    } else {
        arg1->next = first;
        first->prev = arg1;
        arg1->prev = (SslSessionNode *)&arg0->session_list_head;
        arg0->session_list_head = arg1;
    }
}
