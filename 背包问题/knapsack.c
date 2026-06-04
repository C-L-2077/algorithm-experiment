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