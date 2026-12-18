/** @file clist.c
 * Implementation for 03_clist. See modules/03_clist/README.md for invariants and costs.
 */
#include "clist.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    void *value;
    struct Node *next;
} Node;

struct CList {
    Node *head, *tail;
    size_t width, count;
};

CList *clist_create(size_t width) {
    if (!width) {
        return NULL;
    }
    CList *list = malloc(sizeof *list);
    if (list) {
        *list = (CList){.width = width};
    }
    return list;
}

size_t clist_size(const CList *list) {
    return list ? list->count : 0;
}

static DsStatus insert(CList *list, const void *value, bool front) {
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
    // Close the ring, including the one-node case.
    list->tail->next = list->head;
    list->count++;
    return DS_OK;
}

DsStatus clist_push_front(CList *list, const void *value) {
    return insert(list, value, true);
}

DsStatus clist_push_back(CList *list, const void *value) {
    return insert(list, value, false);
}

// The predecessor is null when removing the logical head.
static void unlink_node(CList *list, Node *prev, Node *node, void *out) {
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

        list->tail->next = list->head;
    }
    list->count--;
    free(node->value);
    free(node);
}

DsStatus clist_pop_front(CList *list, void *out) {
    if (!list) {
        return DS_INVALID;
    }
    if (!list->count) {
        return DS_EMPTY;
    }
    unlink_node(list, NULL, list->head, out);
    return DS_OK;
}

DsStatus clist_pop_back(CList *list, void *out) {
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

DsStatus clist_get(const CList *list, size_t index, void *out) {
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

DsStatus clist_find(const CList *list, DsMatch match, const void *context, void *out) {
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

DsStatus clist_remove(CList *list, DsMatch match, const void *context, void *out) {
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

void clist_each(const CList *list, DsVisit visit, void *context) {
    if (!list || !visit) {
        return;
    }
    Node *p = list->head;
    for (size_t i = 0; i < list->count; i++, p = p->next) {
        visit(p->value, context);
    }
}

DsStatus clist_rotate(CList *list) {
    if (!list) {
        return DS_INVALID;
    }
    if (!list->count) {
        return DS_EMPTY;
    }
    list->tail = list->head;
    list->head = list->head->next;
    return DS_OK;
}

void clist_destroy(CList *list) {
    if (!list) {
        return;
    }
    while (list->count) {
        clist_pop_front(list, NULL);
    }
    free(list);
}
