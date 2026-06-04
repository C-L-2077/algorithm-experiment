/*
 * 《算法设计与分析》实验代码
 * 学号：20241120164  姓名：王鲸民
 */

/* ========== 实验一：排序问题 ========== */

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

/* ========== 实验二：0-1背包问题 ========== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

typedef struct { int id; double weight, value, ratio; } Item;

void gen(Item *items, int n) {
    for (int i = 0; i < n; i++) {
        items[i].id = i+1;
        items[i].weight = (rand()%10000)/100.0+1.0;   // 1.00~100.00
        items[i].value  = (rand()%90001)/100.0+100.0;   // 100.00~1000.00
        items[i].ratio  = items[i].value/items[i].weight;
    }
}

double now_ms() {
    LARGE_INTEGER freq, cnt;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&cnt);
    return (double)cnt.QuadPart / freq.QuadPart * 1000.0;
}

volatile double sink = 0;

/* 蛮力法 O(2^n) */
double bf(Item *a, int n, double C) {
    double mv=0; long long tot=1LL<<n;
    for (long long m=0;m<tot;m++) {
        double w=0,v=0;
        for (int i=0;i<n;i++) if (m&(1LL<<i)) { w+=a[i].weight; v+=a[i].value; }
        if (w<=C && v>mv) mv=v;
    }
    sink=mv; return mv;
}

/* 动态规划 O(nC) */
double dp(Item *a, int n, double C, size_t *mem) {
    int cap=(int)C;
    size_t sz=(size_t)(n+1)*(cap+1);
    *mem = sz * sizeof(double);
    if (sz>200000000) return -1;
    double *d=(double*)calloc(sz,sizeof(double));
    if (!d) return -1;
    for (int i=1;i<=n;i++) {
        int w=(int)a[i-1].weight; double v=a[i-1].value;
        for (int c=0;c<=cap;c++) {
            d[i*(cap+1)+c]=d[(i-1)*(cap+1)+c];
            if (c>=w) { double t=d[(i-1)*(cap+1)+(c-w)]+v; if(t>d[i*(cap+1)+c]) d[i*(cap+1)+c]=t; }
        }
    }
    double r=d[n*(cap+1)+cap]; free(d); sink=r; return r;
}

/* 贪心法 O(n log n) */
int cmpR(const void *a,const void *b) { double r1=((Item*)a)->ratio,r2=((Item*)b)->ratio; return r1>r2?-1:r1<r2?1:0; }

double greedy(Item *a, int n, double C, size_t *mem) {
    *mem = n * sizeof(Item);
    Item *s=(Item*)malloc(*mem);
    memcpy(s,a,*mem); qsort(s,n,sizeof(Item),cmpR);
    double tw=0,tv=0;
    for (int i=0;i<n;i++) if (tw+s[i].weight<=C) { tw+=s[i].weight; tv+=s[i].value; }
    free(s); sink=tv; return tv;
}

/* 回溯法 */
double best;
size_t bt_mem;
void bt(Item *a,int n,double C,int d,double cw,double cv) {
    if (d==n) { if(cv>best) best=cv; return; }
    double bnd=cv,rem=C-cw;
    for (int i=d;i<n&&rem>0;i++) {
        if(a[i].weight<=rem) { bnd+=a[i].value; rem-=a[i].weight; }
        else { bnd+=a[i].ratio*rem; break; }
    }
    if (bnd<=best) return;
    if (cw+a[d].weight<=C) bt(a,n,C,d+1,cw+a[d].weight,cv+a[d].value);
    bt(a,n,C,d+1,cw,cv);
}

double backtrack(Item *a, int n, double C, size_t *mem) {
    *mem = n * sizeof(Item) + n * sizeof(int);
    Item *s=(Item*)malloc(n*sizeof(Item));
    memcpy(s,a,n*sizeof(Item)); qsort(s,n,sizeof(Item),cmpR);
    best=0; bt(s,n,C,0,0,0); double r=best; free(s); sink=r; return r;
}

/* 内存格式化 */
void fmt_mem(size_t bytes, char *buf) {
    if (bytes >= 1073741824) sprintf(buf, "%.2f GB", bytes/1073741824.0);
    else if (bytes >= 1048576) sprintf(buf, "%.2f MB", bytes/1048576.0);
    else if (bytes >= 1024) sprintf(buf, "%.2f KB", bytes/1024.0);
    else sprintf(buf, "%zu B", bytes);
}

int main() {
    srand((unsigned)time(NULL));
    FILE *fp=fopen("knapsack_results.csv","w");
    if(fp) fprintf(fp,"n\tcapacity\talgorithm\ttime_ms\tvalue\tmemory\n");

    int nvals[]={1000,2000,3000,5000,6000,7000,8000,9000,10000,20000,40000,80000,160000,320000};
    int nn=sizeof(nvals)/sizeof(nvals[0]);
    double caps[]={10000,100000,1000000};
    int nc=3;

    for (int ci=0;ci<nc;ci++) {
        double C=caps[ci];
        printf("\n========================================\n");
        printf("  背包容量 C = %.0f\n", C);
        printf("========================================\n\n");
        printf("%-10s | %-14s %-12s %-10s | %-14s %-12s %-10s | %-14s %-12s %-10s | %-14s %-12s %-10s\n",
               "物品数", "蛮力法(ms)","价值","内存","动态规划(ms)","价值","内存","贪心法(ms)","价值","内存","回溯法(ms)","价值","内存");
        printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");

        for (int ni=0;ni<nn;ni++) {
            int n=nvals[ni];
            Item *a=(Item*)malloc(sizeof(Item)*n);
            gen(a,n);
            double t,v;
            size_t mem;
            char mbuf[32];

            printf("%-10d | ",n);

            // 蛮力法
            if (n<=22) {
                t=now_ms(); v=bf(a,n,C); t=now_ms()-t;
                fmt_mem(n*sizeof(Item),mbuf);
                printf("%-14.2f %-12.2f %-10s | ",t,v,mbuf);
                if(fp) fprintf(fp,"%d\t%.0f\tbruteforce\t%.2f\t%.2f\t%s\n",n,C,t,v,mbuf);
            } else {
                printf("%-14s %-12s %-10s | ","timeout","--","--");
                if(fp) fprintf(fp,"%d\t%.0f\tbruteforce\ttimeout\t0\t--\n",n,C);
            }

            // 动态规划
            t=now_ms(); v=dp(a,n,C,&mem); t=now_ms()-t;
            fmt_mem(mem,mbuf);
            if(v<0) {
                printf("%-14s %-12s %-10s | ","memory_limit","--",mbuf);
                if(fp) fprintf(fp,"%d\t%.0f\tdp\tmemory_limit\t0\t%s\n",n,C,mbuf);
            } else {
                printf("%-14.2f %-12.2f %-10s | ",t,v,mbuf);
                if(fp) fprintf(fp,"%d\t%.0f\tdp\t%.2f\t%.2f\t%s\n",n,C,t,v,mbuf);
            }

            // 贪心法
            t=now_ms(); v=greedy(a,n,C,&mem); t=now_ms()-t;
            fmt_mem(mem,mbuf);
            printf("%-14.2f %-12.2f %-10s | ",t,v,mbuf);
            if(fp) fprintf(fp,"%d\t%.0f\tgreedy\t%.2f\t%.2f\t%s\n",n,C,t,v,mbuf);

            // 回溯法
            if (n<=30) {
                t=now_ms(); v=backtrack(a,n,C,&mem); t=now_ms()-t;
                fmt_mem(mem,mbuf);
                printf("%-14.2f %-12.2f %-10s\n",t,v,mbuf);
                if(fp) fprintf(fp,"%d\t%.0f\tbacktrack\t%.2f\t%.2f\t%s\n",n,C,t,v,mbuf);
            } else {
                printf("%-14s %-12s %-10s\n","timeout","--","--");
                if(fp) fprintf(fp,"%d\t%.0f\tbacktrack\ttimeout\t0\t--\n",n,C);
            }

            free(a);
        }
    }

    if(fp){fclose(fp); printf("\n结果已保存至 knapsack_results.csv\n");}
    return 0;
}