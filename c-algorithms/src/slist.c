#include "slist.h"
#include <stdlib.h>

static slist_node_t *new_node(int value)
{
    slist_node_t *n = (slist_node_t *)malloc(sizeof(slist_node_t));
    if (n) { n->value = value; n->next = NULL; }
    return n;
}

slist_node_t *slist_push_front(slist_node_t **head, int value)
{
    if (!head) return NULL;
    slist_node_t *n = new_node(value);
    if (!n) return NULL;
    n->next = *head;
    *head = n;
    return n;
}

slist_node_t *slist_push_back(slist_node_t **head, int value)
{
    if (!head) return NULL;
    slist_node_t *n = new_node(value);
    if (!n) return NULL;
    if (!*head) { *head = n; return n; }
    slist_node_t *p = *head;
    while (p->next) p = p->next;
    p->next = n;
    return n;
}

int slist_pop_front(slist_node_t **head, int *out)
{
    if (!head || !*head) return -1;
    slist_node_t *n = *head;
    *head = n->next;
    if (out) *out = n->value;
    free(n);
    return 0;
}

int slist_remove(slist_node_t **head, int value)
{
    if (!head) return -1;
    slist_node_t **pp = head;
    while (*pp) {
        if ((*pp)->value == value) {
            slist_node_t *dead = *pp;
            *pp = dead->next;
            free(dead);
            return 0;
        }
        pp = &(*pp)->next;
    }
    return -1;
}

slist_node_t *slist_find(const slist_node_t *head, int value)
{
    while (head) {
        if (head->value == value) return (slist_node_t *)head;
        head = head->next;
    }
    return NULL;
}

size_t slist_size(const slist_node_t *head)
{
    size_t n = 0;
    while (head) { ++n; head = head->next; }
    return n;
}

void slist_reverse(slist_node_t **head)
{
    if (!head) return;
    slist_node_t *prev = NULL, *cur = *head;
    while (cur) {
        slist_node_t *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    *head = prev;
}

void slist_foreach(const slist_node_t *head, slist_visit_t visit, void *ctx)
{
    if (!visit) return;
    while (head) {
        visit(head->value, ctx);
        head = head->next;
    }
}

void slist_clear(slist_node_t **head)
{
    if (!head) return;
    slist_node_t *cur = *head;
    while (cur) {
        slist_node_t *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}
