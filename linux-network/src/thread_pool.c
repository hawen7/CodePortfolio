#include "thread_pool.h"
#include <pthread.h>
#include <stdlib.h>

typedef struct task {
    task_fn_t     fn;
    void         *arg;
    struct task  *next;
} task_t;

struct thread_pool {
    pthread_t       *threads;
    size_t           nthreads;
    task_t          *head, *tail;
    size_t           pending, cap;
    pthread_mutex_t  mu;
    pthread_cond_t   not_empty, not_full;
    int              stop;
};

static void *worker(void *arg)
{
    thread_pool_t *p = (thread_pool_t *)arg;
    for (;;) {
        pthread_mutex_lock(&p->mu);
        while (p->pending == 0 && !p->stop) pthread_cond_wait(&p->not_empty, &p->mu);
        if (p->stop && p->pending == 0) { pthread_mutex_unlock(&p->mu); break; }
        task_t *t = p->head;
        p->head = t->next;
        if (!p->head) p->tail = NULL;
        --p->pending;
        pthread_cond_signal(&p->not_full);
        pthread_mutex_unlock(&p->mu);
        t->fn(t->arg);
        free(t);
    }
    return NULL;
}

thread_pool_t *thread_pool_create(size_t threads, size_t queue_cap)
{
    if (threads == 0 || queue_cap == 0) return NULL;
    thread_pool_t *p = calloc(1, sizeof(*p));
    if (!p) return NULL;
    p->threads = calloc(threads, sizeof(pthread_t));
    if (!p->threads) { free(p); return NULL; }
    p->nthreads = threads; p->cap = queue_cap;
    pthread_mutex_init(&p->mu, NULL);
    pthread_cond_init(&p->not_empty, NULL);
    pthread_cond_init(&p->not_full, NULL);
    for (size_t i = 0; i < threads; ++i)
        if (pthread_create(&p->threads[i], NULL, worker, p) != 0) { p->nthreads = i; break; }
    return p;
}

int thread_pool_submit(thread_pool_t *p, task_fn_t fn, void *arg)
{
    if (!p || !fn) return -1;
    pthread_mutex_lock(&p->mu);
    while (p->pending == p->cap && !p->stop) pthread_cond_wait(&p->not_full, &p->mu);
    if (p->stop) { pthread_mutex_unlock(&p->mu); return -1; }
    task_t *t = malloc(sizeof(*t));
    if (!t) { pthread_mutex_unlock(&p->mu); return -1; }
    t->fn = fn; t->arg = arg; t->next = NULL;
    if (p->tail) p->tail->next = t; else p->head = t;
    p->tail = t;
    ++p->pending;
    pthread_cond_signal(&p->not_empty);
    pthread_mutex_unlock(&p->mu);
    return 0;
}

size_t thread_pool_pending(const thread_pool_t *p)
{
    return p ? p->pending : 0;
}

void thread_pool_destroy(thread_pool_t *p)
{
    if (!p) return;
    pthread_mutex_lock(&p->mu);
    p->stop = 1;
    pthread_cond_broadcast(&p->not_empty);
    pthread_cond_broadcast(&p->not_full);
    pthread_mutex_unlock(&p->mu);
    for (size_t i = 0; i < p->nthreads; ++i) pthread_join(p->threads[i], NULL);
    task_t *t = p->head;
    while (t) { task_t *n = t->next; free(t); t = n; }
    pthread_cond_destroy(&p->not_empty);
    pthread_cond_destroy(&p->not_full);
    pthread_mutex_destroy(&p->mu);
    free(p->threads);
    free(p);
}
