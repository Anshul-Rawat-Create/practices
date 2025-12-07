#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node *left;
    struct Node *right;
}node;

node *newnode(int val)
{
    node* temp=(node*)malloc(sizeof(node));
    if(!temp){
        printf("\nMemory exhausted");
        return NULL;
    }
    temp->data=val;
    temp->left=temp->right=NULL;
    return temp;
}

node* lowestCommonAncestor(node* root,node* p,node* q)
{
    if(root==NULL || root==p || root==q){
        return root;
    }
    node* left=lowestCommonAncestor(root->left,p,q);
    node* right=lowestCommonAncestor(root->right,p,q);
    if(left==NULL) return right;
    else if(right==NULL)return left;
    else return root;
}

int main()
{
    /*
            Sample Tree
                  3
                 / \
                5   1
               / \ / \
              6  2 0  8
                / \
               7   4

    LCA Examples:
    LCA(5,1) = 3
    LCA(6,4) = 5
    */

    node* root = newnode(3);
    root->left = newnode(5);
    root->right = newnode(1);

    root->left->left = newnode(6);
    root->left->right = newnode(2);

    root->right->left = newnode(0);
    root->right->right = newnode(8);

    root->left->right->left = newnode(7);
    root->left->right->right = newnode(4);

    node* p = root->left;               // node 5
    node* q = root->right;              // node 1
    node* lca = lowestCommonAncestor(root, p, q);
    printf("LCA of %d and %d = %d\n", p->data, q->data, lca->data);

    p = root->left->left;               // node 6
    q = root->left->right->right;       // node 4
    lca = lowestCommonAncestor(root, p, q);
    printf("LCA of %d and %d = %d\n", p->data, q->data, lca->data);

    return 0;
}