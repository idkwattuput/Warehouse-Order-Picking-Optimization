#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#define MAX_N 18
#define INF INT_MAX
int n, dist[MAX_N+1][MAX_N+1];
int *memo;
/* mask contains remaining items; bit j-1 represents item j. */
int tsp(int current, unsigned mask) {
    if (!mask) return dist[current][0];
    size_t index = (size_t)mask * n + (current ? current - 1 : 0);
    if (current && memo[index] != -1) return memo[index];
    int best = INF;
    for (int j=1; j<=n; j++) {
        unsigned bit = 1u << (j-1);
        if (mask & bit) {
            int cost = dist[current][j] + tsp(j, mask ^ bit);
            if (cost < best) best = cost;
        }
    }
    if (current) memo[index] = best;
    return best;
}
int main(void) {
    if (scanf("%d", &n)!=1 || n<1 || n>MAX_N) return 1;
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++)
        if(scanf("%d", &dist[i][j])!=1 || dist[i][j]<0 || dist[i][j]>INT_MAX/(n+1)) return 1;
    unsigned full=(1u<<n)-1;
    size_t cells=(size_t)(full+1)*n;
    int *route=malloc((n+2)*sizeof(int));
    memo=malloc(cells*sizeof(int));
    if(!memo || !route){free(memo);free(route);return 1;}
    clock_t start=clock();
    for(size_t i=0;i<cells;i++) memo[i]=-1;
    int best=tsp(0,full), current=0;
    unsigned mask=full;
    route[0]=0;
    /* Recover the route using the same recurrence, without a parent table. */
    for(int k=1;k<=n;k++) {
        int target=tsp(current,mask);
        for(int j=1;j<=n;j++) {
            unsigned bit=1u<<(j-1);
            if((mask&bit) && dist[current][j]+tsp(j,mask^bit)==target){
                route[k]=j;current=j;mask^=bit;break;
            }
        }
    }
    route[n+1]=0;
    double ms=1000.0*(clock()-start)/CLOCKS_PER_SEC;
    size_t bytes=(cells+n+2)*sizeof(int);
    printf("Minimum distance: %d\nExecution Time: %.6f ms\nMemory Usage: %.6f KB (%zu bytes)\nOptimal route: ",best,ms,bytes/1024.0,bytes);
    for(int k=0;k<=n+1;k++) printf("%d%s",route[k],k==n+1?"\n":" -> ");
    free(memo);free(route);return 0;
}
