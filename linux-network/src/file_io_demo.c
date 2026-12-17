/* mmap 文件拷贝 + CSV 逐行解析，练习文件 I/O 与内存映射 */
#include "thread_pool.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

static int copy_by_mmap(const char* src, const char* dst)
{
    int in = open(src, O_RDONLY);
    if (in < 0) return -1;
    struct stat st;
    if (fstat(in, &st) < 0 || st.st_size == 0) { close(in); return -1; }
    void *p = mmap(NULL, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, in, 0);
    if (p == MAP_FAILED) { close(in); return -1; }
    int out = open(dst, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (out < 0) { munmap(p, (size_t)st.st_size); close(in); return -1; }
    ssize_t written = write(out, p, (size_t)st.st_size);
    munmap(p, (size_t)st.st_size);
    close(out); close(in);
    return written == (ssize_t)st.st_size ? 0 : -1;
}

/* 在映射内存里按行解析 CSV，不做额外拷贝 */
static int parse_csv_mapped(const char* path)
{
    int fd = open(path, O_RDONLY);
    if (fd < 0) return -1;
    struct stat st;
    if (fstat(fd, &st) < 0) { close(fd); return -1; }
    char *p = mmap(NULL, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (p == MAP_FAILED) { close(fd); return -1; }
    size_t off = 0, lines = 0;
    while (off < (size_t)st.st_size) {
        size_t end = off;
        while (end < (size_t)st.st_size && p[end] != '\n') ++end;
        size_t len = end - off;
        if (len && lines > 0) {              /* 跳过表头 */
            int fields = 1;
            for (size_t i = 0; i < len; ++i) if (p[off + i] == ',') ++fields;
            printf("row %zu: %d fields\n", lines, fields);
        }
        ++lines;
        off = end + 1;
    }
    munmap(p, (size_t)st.st_size);
    close(fd);
    return (int)lines;
}

typedef struct { int id; } job_t;
static void print_job(void* arg)
{
    job_t *j = (job_t*)arg;
    printf("task %d done\n", j->id);
    free(j);
}

int main(int argc, char** argv)
{
    const char* src = argc > 1 ? argv[1] : "sample.csv";
    if (copy_by_mmap(src, "mmap_copy.csv") == 0) printf("mmap copy ok\n");
    else printf("mmap copy skipped (create sample.csv first)\n");
    parse_csv_mapped(src);

    /* 顺带演示线程池：提交 8 个任务 */
    thread_pool_t *pool = thread_pool_create(4, 16);
    if (pool) {
        for (int i = 0; i < 8; ++i) {
            job_t *j = malloc(sizeof(*j));
            j->id = i;
            thread_pool_submit(pool, print_job, j);
        }
        thread_pool_destroy(pool);
    }
    return 0;
}
