/* 多级自定义排序母题（核心代码模式 + C）
 * 机考约 25% 题含多字段排序，qsort 比较器必须「避免减法溢出 + 逐级比较 + 兜底字段」。 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int id; int freq; char name[32]; } item_t;

/* 频次降序 -> 名字字典序升序 -> id 升序兜底（保证严格弱序） */
int cmp_item(const void *a, const void *b)
{
    const item_t *x = (const item_t*)a, *y = (const item_t*)b;
    if (x->freq != y->freq) return (x->freq < y->freq) - (x->freq > y->freq);  /* 降序 */
    int c = strcmp(x->name, y->name);
    if (c != 0) return c;
    return (x->id > y->id) - (x->id < y->id);
}

/* 双字段：主字段升序、次字段降序，减法换比较避免 int 溢出 */
int cmp_pair(const void *a, const void *b)
{
    const int *x = (const int*)a, *y = (const int*)b;
    if (x[0] != y[0]) return (x[0] > y[0]) - (x[0] < y[0]);
    return (y[1] > x[1]) - (y[1] < x[1]);
}

int main(void)
{
    item_t v[4] = {
        {1, 3, "beta"}, {2, 5, "alpha"}, {3, 3, "alpha"}, {4, 5, "alpha"}
    };
    qsort(v, 4, sizeof(item_t), cmp_item);
    assert(v[0].id == 2 && v[0].freq == 5);   /* 频次 5、同名为 alpha、id 升序 */
    assert(v[1].id == 4 && v[1].freq == 5);
    assert(v[2].id == 3 && v[2].freq == 3);
    assert(v[3].id == 1 && v[3].freq == 3);

    int p[4][2] = {{2,9},{1,3},{2,3},{1,7}};
    qsort(p, 4, sizeof(p[0]), cmp_pair);
    assert(p[0][0] == 1 && p[0][1] == 7);
    assert(p[1][0] == 1 && p[1][1] == 3);
    assert(p[2][0] == 2 && p[2][1] == 9);
    assert(p[3][0] == 2 && p[3][1] == 3);
    printf("multi_sort: all tests passed\n");
    return 0;
}
