#include "od_util.h"
#include <stdlib.h>
#include <string.h>

/* ---------- ivec ---------- */
void ivec_init(ivec *v) { v->data = NULL; v->len = 0; v->cap = 0; }
void ivec_push(ivec *v, int x)
{
    if (v->len == v->cap) {
        size_t nc = v->cap ? v->cap * 2 : 8;
        int *p = (int*)realloc(v->data, nc * sizeof(int));
        if (!p) return;               /* 机考数据规模下不会走到这里 */
        v->data = p; v->cap = nc;
    }
    v->data[v->len++] = x;
}
void ivec_free(ivec *v) { free(v->data); v->data = NULL; v->len = v->cap = 0; }

/* ---------- istack ---------- */
void istack_init(istack *s) { ivec_init(&s->v); }
void istack_push(istack *s, int x) { ivec_push(&s->v, x); }
int  istack_empty(const istack *s) { return s->v.len == 0; }
int  istack_top(const istack *s) { return istack_empty(s) ? 0 : s->v.data[s->v.len - 1]; }
int  istack_pop(istack *s)
{
    if (istack_empty(s)) return 0;
    return s->v.data[--s->v.len];
}
void istack_free(istack *s) { ivec_free(&s->v); }

/* ---------- iqueue ---------- */
void iqueue_init(iqueue *q, int cap)
{
    if (cap < 1) cap = 1;
    q->data = (int*)malloc((size_t)(cap + 1) * sizeof(int));  /* 留一个空位判满 */
    q->head = q->tail = 0; q->cap = cap + 1;
}
int iqueue_empty(const iqueue *q) { return q->head == q->tail; }
int iqueue_push(iqueue *q, int x)
{
    if ((q->tail + 1) % q->cap == q->head) return 0;
    q->data[q->tail] = x; q->tail = (q->tail + 1) % q->cap;
    return 1;
}
int iqueue_pop(iqueue *q)
{
    if (iqueue_empty(q)) return 0;
    int x = q->data[q->head]; q->head = (q->head + 1) % q->cap;
    return x;
}
void iqueue_free(iqueue *q) { free(q->data); q->data = NULL; q->head = q->tail = q->cap = 0; }

/* ---------- imap ---------- */
static unsigned hash_key(int key)
{
    return ((unsigned)key * 2654435761u) % HASH_BUCKETS;
}
void imap_init(imap *m) { memset(m->buckets, 0, sizeof(m->buckets)); }
int imap_get(const imap *m, int key, int *out)
{
    hnode *p = m->buckets[hash_key(key)];
    while (p) { if (p->key == key) { if (out) *out = p->val; return 1; } p = p->next; }
    return 0;
}
void imap_put(imap *m, int key, int val)
{
    unsigned h = hash_key(key);
    hnode *p = m->buckets[h];
    while (p) { if (p->key == key) { p->val = val; return; } p = p->next; }
    p = (hnode*)malloc(sizeof(hnode));
    if (!p) return;
    p->key = key; p->val = val; p->next = m->buckets[h]; m->buckets[h] = p;
}
int imap_count(const imap *m)
{
    int n = 0;
    for (int i = 0; i < HASH_BUCKETS; ++i)
        for (hnode *p = m->buckets[i]; p; p = p->next) ++n;
    return n;
}
void imap_free(imap *m)
{
    for (int i = 0; i < HASH_BUCKETS; ++i) {
        hnode *p = m->buckets[i];
        while (p) { hnode *nx = p->next; free(p); p = nx; }
        m->buckets[i] = NULL;
    }
}

/* ---------- od_split ---------- */
static int is_delim(char c, const char *delim)
{
    for (const char *p = delim; *p; ++p) if (c == *p) return 1;
    return 0;
}
char **od_split(const char *s, const char *delim, int *out_len)
{
    *out_len = 0;
    if (!s || !delim) return NULL;
    char **arr = NULL;
    int n = 0, cap = 0;
    const char *p = s;
    while (*p) {
        while (*p && is_delim(*p, delim)) ++p;
        if (!*p) break;
        const char *st = p;
        while (*p && !is_delim(*p, delim)) ++p;
        size_t len = (size_t)(p - st);
        if (n == cap) {
            cap = cap ? cap * 2 : 8;
            char **q = (char**)realloc(arr, (size_t)cap * sizeof(char*));
            if (!q) { od_split_free(arr, n); return NULL; }
            arr = q;
        }
        char *tok = (char*)malloc(len + 1);
        memcpy(tok, st, len); tok[len] = '\0';
        arr[n++] = tok;
    }
    *out_len = n;
    return arr;
}
void od_split_free(char **arr, int len)
{
    if (!arr) return;
    for (int i = 0; i < len; ++i) free(arr[i]);
    free(arr);
}

/* ---------- 比较器 ---------- */
int cmp_int_asc(const void *a, const void *b)
{
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);          /* 避免 x-y 溢出 */
}
int cmp_int_desc(const void *a, const void *b) { return cmp_int_asc(b, a); }
