#ifndef SLIST_H
#define SLIST_H

#include <stddef.h>

typedef struct slist_node {
    int                  value;
    struct slist_node   *next;
} slist_node_t;

typedef void (*slist_visit_t)(int value, void *ctx);

slist_node_t *slist_push_front(slist_node_t **head, int value);
slist_node_t *slist_push_back(slist_node_t **head, int value);
int           slist_pop_front(slist_node_t **head, int *out);
int           slist_remove(slist_node_t **head, int value);
slist_node_t *slist_find(const slist_node_t *head, int value);
size_t        slist_size(const slist_node_t *head);
void          slist_reverse(slist_node_t **head);
void          slist_foreach(const slist_node_t *head, slist_visit_t visit, void *ctx);
void          slist_clear(slist_node_t **head);

#endif /* SLIST_H */
