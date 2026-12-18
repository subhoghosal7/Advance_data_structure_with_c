/** @file slist.c
 * Implementation for 01_slist. See modules/01_slist/README.md for invariants and costs.
 */
#include "slist.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    void *value;
    struct Node *next;
} Node;

struct SList {
    Node *head, *tail;
    size_t width, count;
};

SList *slist_create(size_t width) {
    if (!width) {
        return NULL;
    }
    SList *list = malloc(sizeof *list);
    if (list) {
        *list = (SList){.width = width};
    }
    return list;
}

size_t slist_size(const SList *list) {
    return list ? list->count : 0;
}

static DsStatus insert(SList *list, const void *value, bool front) {
    if (!list || !value) {
        return DS_INVALID;
    }
    Node *node = malloc(sizeof *node);
    if (!node) {
        return DS_NOMEM;
    }
    node->value = malloc(list->width);
    if (!node->value) {
        free(node);
        return DS_NOMEM;
    }
    memcpy(node->value, value, list->width);
    node->next = NULL;
    if (!list->count) {
        list->head = list->tail = node;
    } else if (front) {
        node->next = list->head;
        list->head = node;
    } else {
        list->tail->next = node;
        list->tail = node;
    }

    list->count++;
    return DS_OK;
}

DsStatus slist_push_front(SList *list, const void *value) {
    return insert(list, value, true);
}

DsStatus slist_push_back(SList *list, const void *value) {
    return insert(list, value, false);
}

// The predecessor is null when removing the logical head.
static void unlink_node(SList *list, Node *prev, Node *node, void *out) {
    if (out) {
        memcpy(out, node->value, list->width);
    }
    if (list->count == 1) {
        list->head = list->tail = NULL;
    } else {
        if (prev) {
            prev->next = node->next;
        } else {
            list->head = node->next;
        }
        if (node == list->tail) {
            list->tail = prev;
        }
    }
    list->count--;
    free(node->value);
    free(node);
}

DsStatus slist_pop_front(SList *list, void *out) {
    if (!list) {
        return DS_INVALID;
    }
    if (!list->count) {
        return DS_EMPTY;
    }
    unlink_node(list, NULL, list->head, out);
    return DS_OK;
}

DsStatus slist_pop_back(SList *list, void *out) {
    if (!list) {
        return DS_INVALID;
    }
    if (!list->count) {
        return DS_EMPTY;
    }
    Node *prev = NULL;
    for (Node *p = list->head; p != list->tail; p = p->next) {
        prev = p;
    }
    unlink_node(list, prev, list->tail, out);
    return DS_OK;
}

DsStatus slist_get(const SList *list, size_t index, void *out) {
    if (!list || !out) {
        return DS_INVALID;
    }
    if (index >= list->count) {
        return DS_RANGE;
    }
    Node *p = list->head;
    while (index--) {
        p = p->next;
    }
    memcpy(out, p->value, list->width);
    return DS_OK;
}

DsStatus slist_find(const SList *list, DsMatch match, const void *context, void *out) {
    if (!list || !match || !out) {
        return DS_INVALID;
    }
    Node *p = list->head;
    for (size_t i = 0; i < list->count; i++, p = p->next) {
        if (match(p->value, context)) {
            memcpy(out, p->value, list->width);
            return DS_OK;
        }
    }
    return DS_MISSING;
}

DsStatus slist_remove(SList *list, DsMatch match, const void *context, void *out) {
    if (!list || !match) {
        return DS_INVALID;
    }
    Node *prev = NULL, *p = list->head;
    for (size_t i = 0; i < list->count; i++, prev = p, p = p->next) {
        if (match(p->value, context)) {
            unlink_node(list, prev, p, out);
            return DS_OK;
        }
    }
    return DS_MISSING;
}

void slist_each(const SList *list, DsVisit visit, void *context) {
    if (!list || !visit) {
        return;
    }
    Node *p = list->head;
    for (size_t i = 0; i < list->count; i++, p = p->next) {
        visit(p->value, context);
    }
}

void slist_destroy(SList *list) {
    if (!list) {
        return;
    }
    while (list->count) {
        slist_pop_front(list, NULL);
    }
    free(list);
}
