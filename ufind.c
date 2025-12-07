#include<stdio.h>
#include<stdlib.h>

int arr[7];

void init(){
    for(int i=0;i<7;i++)
        arr[i]=i;
}

int find(int x)
{
    if(arr[x])return x;
    return find(arr[x]);
}

void unionf(int a,int b)
{
    int x=find(a);
    int y=find(b);
    if(x==y) return;
    arr[y]=x;
}