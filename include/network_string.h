#ifndef RAC4_NETWORK_STRING_H
#define RAC4_NETWORK_STRING_H

#include "common.h"

typedef struct {
    char *first;
    char *second;
} NetworkStringPair;

s32 func_01EEDFE0(char *text);
char *func_01EEDCD0(char *destination, char *source, u32 size);
void func_01F041A0(NetworkStringPair *entry, char *key, char *value);

#endif
