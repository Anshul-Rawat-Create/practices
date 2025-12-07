#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
    int ver;
    struct Node* next;
}node;

//graph sturcture
typedef struct graph{
    int v;
    node* adj[100];
}g;

node* createNode(int v)
{
    node* newnode=(node*)malloc(sizeof(node));
    newnode->ver=v;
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

void addEdge(g* graph, int u, int v)
{
    node* edge=createNode(v);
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

int main() {
    g* graph = creategraph(5);

    addEdge(graph, 0, 1);
    addEdge(graph, 0, 4);
    addEdge(graph, 1, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 1, 4);
    addEdge(graph, 2, 3);
    addEdge(graph, 3, 4);

    printgraph(graph);

    return 0;
}