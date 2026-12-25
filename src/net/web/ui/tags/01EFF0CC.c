/* cflags: @ee296 -Os -G0 -mno-split-addresses @eeas */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Client Client;
typedef struct Session Session;

typedef struct ClientClass {
    u8 pad0[0x3C];
    char *(*name)(Client *);
} ClientClass;

struct Client {
    u8 pad0[0xB0];
    ClientClass *cls;
    u8 padB4[4];
    s32 open;
};

typedef struct Group {
    Client *members[64];
    char name[0x80];
    s32 count;
} Group;

typedef struct Table {
    u8 pad0[0x2E0];
    Group groups[64];
} Table;

struct Session {
    s32 pad0;
    Table table;
};

typedef struct MessageClass {
    u8 pad0[0xC];
    void (*send)(void *message, s32 kind, const char *text);
} MessageClass;

typedef struct Message {
    MessageClass *cls;
} Message;

extern s32 libc_strcmp(const char *, const char *);
extern void func_01EFDCD4(Client *, s32);
extern Message *func_01EEE39C(void);
extern void assert_fail(const char *, s32);
extern char D_0019D9E8[];
extern char D_0019DA48[];
extern char D_0019DA58[];

/* Finds the group with the client's name and announces the client to each member: the client itself gets
   a message by its state, the others are only closed if they are open. */
void func_01EFF0CC(Session *session, Client *client) {
    s32 i;
    s32 j;
    s32 count;
    char *name = client->cls->name(client);

    i = 0;
    do {
        if (libc_strcmp(session->table.groups[i].name, D_0019DA58) == 0) {
            break;
        }
        if (libc_strcmp(session->table.groups[i].name, name) == 0) {
            count = session->table.groups[i].count;
            for (j = 0; j < count; j++) {
                Client *member = session->table.groups[i].members[j];

                if (member == NULL) {
                    assert_fail(D_0019D9E8, 0x17A);
                }
                if (member == client) {
                    if (member->open == 0) {
                        func_01EFDCD4(member, 1);
                        {
                            Message *message = func_01EEE39C();
                            message->cls->send(message, 2, D_0019DA48);
                        }
                    } else {
                        Message *message = func_01EEE39C();
                        message->cls->send(message, 6, D_0019DA48);
                    }
                } else if (member->open != 0) {
                    func_01EFDCD4(member, 0);
                }
            }
            break;
        }
        i++;
    } while (i < 64);
}
