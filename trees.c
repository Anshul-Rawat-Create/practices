#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
    char data;
    struct Node *left;
    struct Node *right;
}node;

node* q[20];
int front=-1,rear=-1;

void enqueue(node* val)
{
    if(rear==19) return;
    if(rear==-1){
        rear=front=0;
    }
    else rear++;
    q[rear]=val;
}

void dequeue()
{
    if(front==-1) return;
    if(front==rear) front=rear=-1;
    else front++;
}

int isempty()
{
    return front==-1;
}

node* qfront()
{
    return q[front];
}

void LevelOrder(node* root)
{
    if(root==NULL) return;
    enqueue(root);
    while(!isempty())
    {
        node* curr=qfront();
        printf("%c ",curr->data);
        if(curr->left!=NULL) enqueue(curr->left);
        if(curr->right!=NULL) enqueue(curr->right);
        dequeue();
    }
}

void zigzag(node* root)
{
    if(root==NULL) return;
    int flag=0;
    enqueue(root);
    while(!isempty())
    {
        int levelCount=rear-front+1;
        //temp array to store this level
        char arr[20];
        int idx=0;
        //process all the nodes in the current level
        while(levelCount--)
        {
            node* curr=qfront();
            arr[idx++]=curr->data;
            if(curr->left)enqueue(curr->left);
            if(curr->right)enqueue(curr->right);
            dequeue();
        }
        //print based on the direction
        if(flag==0)
        {
            for(int i=0;i<idx;i++)
                printf("%c ",arr[i]);
        }
        else
        {
            for(int i=idx-1;i>=0;i--)
            {
                printf("%c ",arr[i]);
            }
        }
        flag=!flag;
    }
}

int main()
{
    node* root = (node*)malloc(sizeof(node));
    node* A = (node*)malloc(sizeof(node));
    node* B = (node*)malloc(sizeof(node));
    node* C = (node*)malloc(sizeof(node));
    node* D = (node*)malloc(sizeof(node));

    // Assign data
    root->data = 'A';
    A->data = 'B';
    B->data = 'C';
    C->data = 'D';
    D->data = 'E';

    root->left = A;
    root->right = B;

    A->left = C;
    A->right = D;

    B->left = NULL;
    B->right = NULL;

    C->left = NULL;
    C->right = NULL;

    D->left = NULL;
    D->right = NULL;

    printf("Level Order Traversal: ");
    LevelOrder(root);

    printf("\nZigZag traversal:");
    zigzag(root);

    return 0;
}
