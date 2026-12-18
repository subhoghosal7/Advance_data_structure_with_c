/** @file dlist.c
 * Implementation for 02_dlist. See modules/02_dlist/README.md for invariants and costs.
 */
#include "dlist.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    void *value;
    struct Node *next;
    struct Node *prev;
} Node;

struct DList {
    Node *head, *tail;
    size_t width, count;
};

DList *dlist_create(size_t width) {
    if (!width) {
        return NULL;
    }
    DList *list = malloc(sizeof *list);
    if (list) {
        *list = (DList){.width = width};
    }
    return list;
}

size_t dlist_size(const DList *list) {
    return list ? list->count : 0;
}

static DsStatus insert(DList *list, const void *value, bool front) {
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
    node->prev = NULL;
    if (!list->count) {
        list->head = list->tail = node;
    } else if (front) {
        node->next = list->head;
        list->head->prev = node;
        list->head = node;
    } else {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    }

    list->count++;
    return DS_OK;
}

DsStatus dlist_push_front(DList *list, const void *value) {
    return insert(list, value, true);
}

DsStatus dlist_push_back(DList *list, const void *value) {
    return insert(list, value, false);
}

// The predecessor is null when removing the logical head.
static void unlink_node(DList *list, Node *prev, Node *node, void *out) {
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
        if (node->next) {
            node->next->prev = prev;
        }
    }
    list->count--;
    free(node->value);
    free(node);
}

DsStatus dlist_pop_front(DList *list, void *out) {
    if (!list) {
        return DS_INVALID;
    }
    if (!list->count) {
        return DS_EMPTY;
    }
    unlink_node(list, NULL, list->head, out);
    return DS_OK;
}

DsStatus dlist_pop_back(DList *list, void *out) {
    if (!list) {
        return DS_INVALID;
    }
    if (!list->count) {
        return DS_EMPTY;
    }
    Node *prev = list->tail->prev;
    unlink_node(list, prev, list->tail, out);
    return DS_OK;
}

DsStatus dlist_get(const DList *list, size_t index, void *out) {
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

DsStatus dlist_find(const DList *list, DsMatch match, const void *context, void *out) {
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

DsStatus dlist_remove(DList *list, DsMatch match, const void *context, void *out) {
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

void dlist_each(const DList *list, DsVisit visit, void *context) {
    if (!list || !visit) {
        return;
    }
    Node *p = list->head;
    for (size_t i = 0; i < list->count; i++, p = p->next) {
        visit(p->value, context);
    }
}

void dlist_reverse_each(const DList *list, DsVisit visit, void *context) {
    if (!list || !visit) {
        return;
    }
    for (Node *p = list->tail; p; p = p->prev) {
        visit(p->value, context);
    }
}

void dlist_destroy(DList *list) {
    if (!list) {
        return;
    }
    while (list->count) {
        dlist_pop_front(list, NULL);
    }
    free(list);
}
