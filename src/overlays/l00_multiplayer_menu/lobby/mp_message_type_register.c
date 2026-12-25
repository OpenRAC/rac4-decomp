#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { char pad[4]; s8 bytes[2]; char pad2[2]; s32 a; s32 b; } Entry;
s32 mp_message_type_count = 0;
extern Entry mp_message_types[];

/* Appends a message type with its handler and context to the table, initializing both mode flags
   from the third argument, and returns its index. */
s32 mp_message_type_register(s32 handler, s32 context, s32 enabled) {
    s32 type_index = mp_message_type_count++;
    s32 i;
    for (i = 1; i >= 0; i--) mp_message_types[type_index].bytes[i] = enabled;
    mp_message_types[type_index].a = handler;
    mp_message_types[type_index].b = context;
    return type_index;
}
