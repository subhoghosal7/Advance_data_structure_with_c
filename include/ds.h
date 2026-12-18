#ifndef DS_H
#define DS_H
#include <stdbool.h>
#include <stddef.h>

typedef enum { DS_LIST, DS_ARRAY } DsStorage;

typedef enum {
    DS_OK,
    DS_INVALID,
    DS_EMPTY,
    DS_RANGE,
    DS_NOMEM,
    DS_MISSING,
    DS_DUPLICATE
} DsStatus;

typedef int (*DsCompare)(const void *a, const void *b);
typedef bool (*DsMatch)(const void *value, const void *context);
typedef void (*DsVisit)(const void *value, void *context);
#endif
