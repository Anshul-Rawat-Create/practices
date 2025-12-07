#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node* left;
    struct Node* right;
}node;

node *arr[100];
int size=0;

void rightView(node* root,int level)
{
    if(root==NULL) return;
    if(level==size)
    {
        arr[size]=root;
        size++;
    }
    rightView(root->right,level+1);
    rightView(root->left,level+1);
}

node* newNode(int data) {
    node* temp = (node*)malloc(sizeof(node));
    temp->data = data;
    temp->left = temp->right = NULL;
    return temp;
}

int main() {
    /*
              1
             / \
            2   3
           / \   \
          4   5   6
                 /
                7
    */

    node* root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->right = newNode(5);
    root->right->right = newNode(6);
    root->right->right->left = newNode(7);

    rightView(root, 0);

    // Print the right view
    printf("Right View of the Tree: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]->data);
    }
    printf("\n");

    return 0;
}