#include<stdio.h>
#include<stdlib.h>

//edge sturcture
typedef struct Node{
    int ver;
    int w;
    struct Node* next;
}node;

//graph sturcture
typedef struct graph{
    int v;
    node* adj[100];
}g;

//union-find
typedef struct{
    int p;
    int rank;
}unionset;

int find(unionset* set,int x)
{
    if(set[x].p!=x) set[x].p=find(set,set[x].p);
    return set[x].p;
}

void funion(unionset* set,int a, int b){
    a=find(set,a);
    b=find(set,b);
    if(a==b) return;
    if(set[a].rank<set[b].rank) set[a].p=b;
    else if(set[a].rank>set[b].rank)set[b].p=a;
    else{
        set[b].p=a;
        set[a].rank++;
    }
}

//graph functions

node* createNode(int v,int w)
{
    node* newnode=(node*)malloc(sizeof(node));
    newnode->ver=v;
    newnode->w=w;
    newnode->next=NULL;
    return newnode;
}

g* creategraph(int v){
    g* graph=(g*)malloc(sizeof(g));
    graph->v=v;
    for(int i=0;i<v;i++)
    {
        graph->adj[i]=NULL;
    }
    return graph;
}

void addEdge(g* graph, int u, int v, int w)
{
    node* edge=createNode(v,w);
    edge->next=graph->adj[u];
    graph->adj[u]=edge;
}

void printgraph(g* graph){
    for(int i=0;i<graph->v;i++)
    {
        printf("%d->",i);
        node* temp=graph->adj[i];
        while(temp){
            printf("%d ",temp->ver);
            temp=temp->next;
        }
        printf("\n");
    }
}

typedef struct{
    int u,v,w;
}Edge;

int cmp(const void* a, const void* b)
{
    return ((Edge*)a)->w-((Edge*)b)->w;
}

void mst(g* graph)
{
    int v=graph->v;
    Edge edges[1000];
    int ecount=0;
    for(int i=0;i<v;i++)
    {
        node* temp=graph->adj[i];
        while(temp)
        {
            if(i<temp->ver)
            {
                edges[ecount].u=i;
                edges[ecount].v=temp->ver;
                edges[ecount].w=temp->w;
                ecount++;
            }
            temp=temp->next;
        }
    }
    //sort edges by weight
    qsort(edges,ecount,sizeof(Edge),cmp);

    unionset set[100];
    for(int i=0;i<v;i++){
        set[i].p=i;
        set[i].rank=0;
    }

    printf("\nMst (kruskal):\n");
    int mst_weight=0;
    for(int i=0;i<ecount;i++)
    {
        int pu=find(set,edges[i].u);
        int pv=find(set,edges[i].v);
        if(pu!=pv){
            printf("%d--%d (w=%d)\n",edges[i].u,edges[i].v,edges[i].w);
        }
        mst_weight+=edges[i].w;
        funion(set,pu,pv);
    }
}

int main()
{
    g* graph = creategraph(5);

    addEdge(graph, 0, 1, 2);
    addEdge(graph, 0, 3, 6);
    addEdge(graph, 1, 2, 3);
    addEdge(graph, 1, 3, 8);
    addEdge(graph, 1, 4, 5);
    addEdge(graph, 2, 4, 7);
    addEdge(graph, 3, 4, 9);

    printgraph(graph);

    mst(graph);

    return 0;
}