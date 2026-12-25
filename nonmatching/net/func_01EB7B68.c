/* Not matching yet: BYTES 10/588 (4 words differ) (tools/try_func.py func_01EB7B68 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"

typedef enum { MODE_0, MODE_1 } Mode;
typedef struct Peer Peer;

typedef struct {
    s32 status;
    Mode  first;
    Mode  second;
    u8 pad0C[0x18];
    u16 token;
} Slot;

typedef struct {
    void *transport;
    u8 pad04[0x180];
    Slot *slot;
    u8 pad188[0x1A];
    u16 target;
    u8 pad1A4[0x2C];
    Mode  option1;
    Mode  option2;
    u8 pad1D8[0x18];
    void *context;
} Conn;

typedef struct {
    NetAddressWords first;
    NetAddressWords second;
    Mode  firstId;
    Mode  secondId;
    u16 token;
} Target;

typedef struct {
    NetAddressWords address;
    s32  id;
    s32  index;
    u16 key;
    s32  option1;
    s32  option2;
    void (*onFirst)(void *, void *, u32, s32, void **);
    void (*onSecond)(s32, s32, u8 *, s32, s32, s32, s32 *);
    Conn *owner;
} Request;

extern void *func_0011A518(void *, s32, u32);
extern void func_01EA8B78(void *);
extern s32 func_01EA8BD0(NetAddressWords, NetAddressWords);
extern void func_01EB8EF8(void *, void *, u32, s32, void **);
extern void func_01EB9000(s32, s32, u8 *, s32, s32, s32, s32 *);
extern void func_01EB9880(void *, s32 *, u16 *);
extern void func_01EBD390(void *, void *);
extern s32 func_01EBE248(void *, void *, void **);

/* Start a connection to a target through each of its two addresses that is set. */
s32 func_01EB7B68(Conn *c, Target *target, void *context)
{
    Request one, two;
    u16 index = 0xFFFE;
    s32 status = 0;
    Slot *slot;
    s32 error;

    if (c == NULL)
        return 2;
    func_01EB9880(c, &status, &index);
    if (status == 0) {
    slot = c->slot;
    func_01EBD390(c, slot);
    if (func_01EA8BD0(target->first, target->second) && target->firstId == target->secondId) {
        func_01EA8B78(&target->first);
        target->firstId = 0;
    }
    if (!func_01EA8BA0(target->second) && target->secondId) {
        Mode old;

        func_0011A518(&two, 0, sizeof(two));
        two.address = target->second;
        two.id = target->secondId;
        two.index = 0;
        two.key = target->token;
        two.option1 = c->option1;
        two.option2 = c->option2;
        old = slot->second;
        two.onFirst = func_01EB8EF8;
        two.onSecond = func_01EB9000;
        two.owner = c;
        if (old)
            return 0xD2F3;
        error = func_01EBE248(c->transport, &two, (void **)&slot->second);
        if (error)
            return error;
        {
            u16 token = target->token;

            c->target = 0;
            slot->status = 1;
            slot->token = token;
        }
    }
    if (!func_01EA8BA0(target->first) && target->firstId) {
        Mode old;

        func_0011A518(&one, 0, sizeof(one));
        one.address = target->first;
        one.id = target->firstId;
        one.index = 0;
        one.key = target->token;
        one.option1 = c->option1;
        one.option2 = c->option2;
        old = slot->first;
        one.onFirst = func_01EB8EF8;
        one.onSecond = func_01EB9000;
        one.owner = c;
        if (old)
            return 0xD2F3;
        error = func_01EBE248(c->transport, &one, (void **)&slot->first);
        if (error)
            return error;
        {
            u16 token = target->token;

            c->target = 0;
            slot->status = 1;
            slot->token = token;
        }
    }
    if (slot->status != 1)
        return 0xD4ED;
    c->context = context;
    return 0;
    }
    return 0xD4E7;
}
