/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Name of an X.509 attribute type (OID 2.5.4.n), long or short form. */
const char *dnas_attribute_get_label(u8 *oid, s32 length, s32 shortName)
{
    if (length != 3) {
        return NULL;
    }
    if (oid[0] != 0x55 || oid[1] != 4) {
        return NULL;
    }
    switch (oid[2]) {
    case 3:
        return !shortName ? "commonName" : "CN";
    case 4:
        return !shortName ? "surname" : "S";
    case 5:
        return !shortName ? "serialNumber" : "SN";
    case 6:
        return !shortName ? "countryName" : "C";
    case 7:
        return !shortName ? "localityName" : "L";
    case 8:
        return !shortName ? "stateOrProvinceName" : "ST";
    case 10:
        return !shortName ? "organizationName" : "O";
    case 11:
        return !shortName ? "organizationalUnitName" : "OU";
    case 12:
        return !shortName ? "title" : "T";
    case 13:
        return !shortName ? "description" : "D";
    case 42:
        return !shortName ? "givenName" : "G";
    case 43:
        return !shortName ? "initials" : "I";
    case 45:
        return !shortName ? "uniqueIdentifier" : "UID";
    }
    return NULL;
}
