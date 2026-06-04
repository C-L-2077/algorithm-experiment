#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ==================== 全局计数器 ==================== */
long long bubble_cmp_count = 0;
long long merge_cmp_count  = 0;
long long quick_cmp_count  = 0;

/* ==================== 子问题规模记录 ==================== */
#define MAX_RECORDS 10000000

typedef struct {
    int *sizes;
    int count;
    int capacity;
} SubProblemLog;

void init_log(SubProblemLog *log) {
    log->capacity = 1024;
    log->sizes = (int *)malloc(sizeof(int) * log->capacity);
    log->count = 0;
}

void record_size(SubProblemLog *log, int size) {
    if (log->count >= log->capacity) {
        log->capacity *= 2;
        log->sizes = (int *)realloc(log->sizes, sizeof(int) * log->capacity);
    }
    log->sizes[log->count++] = size;
}

void free_log(SubProblemLog *log) {
    free(log->sizes);
    log->sizes = NULL;
    log->count = 0;
}

SubProblemLog merge_log, quick_log;

/* ==================== 冒泡排序 ==================== */
void bubble_sort(int arr[], int n) {
    bubble_cmp_count = 0;
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            bubble_cmp_count++;
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

/* ==================== 合并排序 ==================== */
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = (int *)malloc(sizeof(int) * n1);
    int *R = (int *)malloc(sizeof(int) * n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        merge_cmp_count++;
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort_rec(int arr[], int left, int right) {
    record_size(&merge_log, right - left + 1);
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_rec(arr, left, mid);
        merge_sort_rec(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void merge_sort(int arr[], int n) {
    merge_cmp_count = 0;
    free_log(&merge_log);
    init_log(&merge_log);
    merge_sort_rec(arr, 0, n - 1);
}

/* ==================== 快速排序 ==================== */
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        quick_cmp_count++;
        if (arr[j] <= pivot) {
            i++;
            int tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
        }
    }
    int tmp = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = tmp;
    return i + 1;
}

void quick_sort_rec(int arr[], int low, int high) {
    record_size(&quick_log, high - low + 1);
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_rec(arr, low, pi - 1);
        quick_sort_rec(arr, pi + 1, high);
    }
}

void quick_sort(int arr[], int n) {
    quick_cmp_count = 0;
    free_log(&quick_log);
    init_log(&quick_log);
    quick_sort_rec(arr, 0, n - 1);
}

/* ==================== 工具函数 ==================== */
void generate_random(int arr[], int n, int max_val) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % max_val + 1;
    }
}

void copy_array(int src[], int dst[], int n) {
    memcpy(dst, src, sizeof(int) * n);
}

/* ==================== 主函数 ==================== */
int main() {
    srand((unsigned)time(NULL));

    /* ---- 任务①：两次生成100个随机数 ---- */
    printf("========== 任务①：两次100个随机数对比 ==========\n\n");
    {
        int n = 100;
        int *orig = (int *)malloc(sizeof(int) * n);
        int *work = (int *)malloc(sizeof(int) * n);

        printf("--- 第一次生成 ---\n");
        generate_random(orig, n, 10000);
        printf("数据: ");
        for (int i = 0; i < n; i++) printf("%d ", orig[i]);
        printf("\n");

        copy_array(orig, work, n); bubble_sort(work, n);
        printf("冒泡排序比较次数: %lld\n", bubble_cmp_count);

        copy_array(orig, work, n); merge_sort(work, n);
        printf("合并排序比较次数: %lld\n", merge_cmp_count);

        copy_array(orig, work, n); quick_sort(work, n);
        printf("快速排序比较次数: %lld\n\n", quick_cmp_count);

        printf("--- 第二次生成 ---\n");
        generate_random(orig, n, 10000);
        printf("数据: ");
        for (int i = 0; i < n; i++) printf("%d ", orig[i]);
        printf("\n");

        copy_array(orig, work, n); bubble_sort(work, n);
        printf("冒泡排序比较次数: %lld\n", bubble_cmp_count);

        copy_array(orig, work, n); merge_sort(work, n);
        printf("合并排序比较次数: %lld\n", merge_cmp_count);

        copy_array(orig, work, n); quick_sort(work, n);
        printf("快速排序比较次数: %lld\n\n", quick_cmp_count);

        free(orig);
        free(work);
    }

    /* ---- 任务②：不同规模比较次数 ---- */
    printf("========== 任务②：不同规模比较次数统计 ==========\n\n");
    int scales[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
    int num_scales = sizeof(scales) / sizeof(scales[0]);

    printf("%-10s %-20s %-20s %-20s\n", "规模", "冒泡排序", "合并排序", "快速排序");
    printf("--------------------------------------------------------------\n");

    for (int s = 0; s < num_scales; s++) {
        int n = scales[s];
        int *orig = (int *)malloc(sizeof(int) * n);
        int *work = (int *)malloc(sizeof(int) * n);
        generate_random(orig, n, 1000000);

        copy_array(orig, work, n); bubble_sort(work, n);
        long long bc = bubble_cmp_count;

        copy_array(orig, work, n); merge_sort(work, n);
        long long mc = merge_cmp_count;

        copy_array(orig, work, n); quick_sort(work, n);
        long long qc = quick_cmp_count;

        printf("%-10d %-20lld %-20lld %-20lld\n", n, bc, mc, qc);

        free(orig);
        free(work);
    }

    /* ---- 任务③：记录子问题规模 ---- */
    printf("\n========== 任务③：子问题规模记录（部分规模展示）==========\n\n");
    int sub_scales[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
    int num_sub = sizeof(sub_scales) / sizeof(sub_scales[0]);

    for (int s = 0; s < num_sub; s++) {
        int n = sub_scales[s];
        int *orig = (int *)malloc(sizeof(int) * n);
        int *work = (int *)malloc(sizeof(int) * n);
        generate_random(orig, n, 1000000);

        /* 合并排序 */
        copy_array(orig, work, n);
        merge_sort(work, n);
        printf("合并排序 n=%d: 比较次数=%lld, 递归调用次数=%d\n",
               n, merge_cmp_count, merge_log.count);
        if (n <= 100) {
            printf("  子问题规模: ");
            for (int i = 0; i < merge_log.count; i++) printf("%d ", merge_log.sizes[i]);
            printf("\n");
        }

        /* 快速排序 */
        copy_array(orig, work, n);
        quick_sort(work, n);
        printf("快速排序 n=%d: 比较次数=%lld, 递归调用次数=%d\n",
               n, quick_cmp_count, quick_log.count);
        if (n <= 100) {
            printf("  子问题规模: ");
            for (int i = 0; i < quick_log.count; i++) printf("%d ", quick_log.sizes[i]);
            printf("\n");
        }
        printf("\n");

        free(orig);
        free(work);
    }

    /* ---- 保存CSV用于绘图 ---- */
    FILE *fp = fopen("sort_results.csv", "w");
    if (fp) {
        fprintf(fp, "n,bubble,merge,quick\n");
        for (int s = 0; s < num_scales; s++) {
            int n = scales[s];
            int *orig = (int *)malloc(sizeof(int) * n);
            int *work = (int *)malloc(sizeof(int) * n);
            generate_random(orig, n, 1000000);

            copy_array(orig, work, n); bubble_sort(work, n);
            long long bc = bubble_cmp_count;

            copy_array(orig, work, n); merge_sort(work, n);
            long long mc = merge_cmp_count;

            copy_array(orig, work, n); quick_sort(work, n);
            long long qc = quick_cmp_count;

            fprintf(fp, "%d,%lld,%lld,%lld\n", n, bc, mc, qc);

            free(orig);
            free(work);
        }
        fclose(fp);
        printf("结果已保存至 sort_results.csv\n");
    }

    return 0;
}