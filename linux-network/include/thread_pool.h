#ifndef THREAD_POOL_H
#define THREAD_POOL_H
#include <stddef.h>

typedef struct thread_pool thread_pool_t;
typedef void (*task_fn_t)(void *arg);

thread_pool_t *thread_pool_create(size_t threads, size_t queue_cap);
int            thread_pool_submit(thread_pool_t *pool, task_fn_t fn, void *arg);
void           thread_pool_destroy(thread_pool_t *pool);
size_t         thread_pool_pending(const thread_pool_t *pool);

#endif
