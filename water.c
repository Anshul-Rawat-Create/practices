#include<stdio.h>
#include<stdlib.h>

typedef struct{
    int u,v,w;
}Edge;

typedef struct{
    int p,rank;
}unionset;

int find(unionset* set,int x)
{
    if(set[x].p!=x) set[x].p=find(set,set[x].p);
    return set[x].p;
}

void funion(unionset* set,int a,int b)
{
    a=find(set,a);
    b=find(set,b);
    if(a==b) return;
    if(set[a].rank<set[b].rank) set[a].p=b;
    if(set[b].rank>set[b].rank) set[b].p=a;
    else{
        set[b].p=a;
        set[a].rank++;
    }
}

int cmp(const void* a, const void* b)
{
    return ((Edge*)a)->w-((Edge*)b)->w;
}

int minCostTosupplyWater(int n,int wells[],int pipes[][3],int pcount){
    Edge edges[1000];
    int e=0;
    //1.Add edges from virtual node 0 to each house
    for(int i=0;i<=n;i++){
        edges[e].u=0;
        edges[e].v=i;
        edges[e].w=wells[i-1];
        e++;
    }
    //add all pipes as edges
    for(int i=0;i<pcount;i++)
    {
        edges[e].u=pipes[i][0];
        edges[e].v=pipes[i][1];
        edges[e].w=pipes[i][2];
        e++;
    }
    //sort edges by weight
    qsort(edges,e,sizeof(Edge),cmp);
    // initialize union-find
    unionset set[n+1];
    for(int i=0;i<=n;i++){
        set[i].p=i;
        set[i].rank=0;
    }
    int cost=0;
    int edges_used=0;
    //take edges in ascending order
    for(int i=0;i<e && edges_used<n;i++)
    {
        int pu=find(set,edges[i].u);
        int pv=find(set,edges[i].v);
        if(pu!=pv)
        {
            funion(set,pu,pv);
            cost+=edges[i].w;
            edges_used++;
        }
    }
    return cost;
}

int main() {
    int n = 3;

    int wells[] = {1, 2, 2};

    int pipes[][3] = {
        {1, 2, 1},
        {2, 3, 1}
    };
    int pcount = 2;

    int ans = minCostTosupplyWater(n, wells, pipes, pcount);
    printf("Minimum cost = %d\n", ans);

    return 0;
}