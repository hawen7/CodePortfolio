#ifndef OD_UTIL_H
#define OD_UTIL_H
/* od_util.h - 华为 OD 核心代码模式常用手写容器（C99）
 * 目标：考前背熟，考场 5 分钟铺好底层，把时间留给算法思路。 */
#include <stddef.h>

/* ---------- 动态 int 数组 ---------- */
typedef struct { int *data; size_t len, cap; } ivec;
void ivec_init(ivec *v);
void ivec_push(ivec *v, int x);
void ivec_free(ivec *v);

/* ---------- int 栈（用 ivec 实现，top = len-1） ---------- */
typedef struct { ivec v; } istack;
void istack_init(istack *s);
void istack_push(istack *s, int x);
int  istack_pop(istack *s);           /* 空栈返回 0，用 istack_empty 先判 */
int  istack_top(const istack *s);
int  istack_empty(const istack *s);
void istack_free(istack *s);

/* ---------- int 环形队列 ---------- */
typedef struct { int *data; int head, tail, cap; } iqueue;
void iqueue_init(iqueue *q, int cap);
int  iqueue_push(iqueue *q, int x);   /* 满返回 0 */
int  iqueue_pop(iqueue *q);           /* 空返回 0，用 iqueue_empty 先判 */
int  iqueue_empty(const iqueue *q);
void iqueue_free(iqueue *q);

/* ---------- int->int 链式哈希 ---------- */
#define HASH_BUCKETS 1024
typedef struct hnode { int key, val; struct hnode *next; } hnode;
typedef struct { hnode *buckets[HASH_BUCKETS]; } imap;
void imap_init(imap *m);
void imap_put(imap *m, int key, int val);   /* 存在则覆盖 */
int  imap_get(const imap *m, int key, int *out);  /* 找到返回 1 */
int  imap_count(const imap *m);
void imap_free(imap *m);

/* ---------- 字符串分割 ---------- */
/* 按 delim 字符集合切分，跳过连续分隔符；返回 malloc 的字符串数组，长度写入 out_len。
 * 用完调 od_split_free。空串/全分隔符返回 NULL 且 out_len=0。 */
char **od_split(const char *s, const char *delim, int *out_len);
void od_split_free(char **arr, int len);

/* ---------- qsort 比较器 ---------- */
int cmp_int_asc(const void *a, const void *b);
int cmp_int_desc(const void *a, const void *b);

#endif /* OD_UTIL_H */
