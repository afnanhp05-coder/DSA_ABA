
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int ltag, rtag;
};

struct Node *root = NULL;

// 1. Create Node
struct Node* createNode(int data) {
    struct Node *newNode =
        (struct Node*)malloc(sizeof(struct Node));

    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->ltag = 0;
    newNode->rtag = 0;

    return newNode;
}

// 2. Insert Node in BST
struct Node* insert(struct Node *root, int data) {
    if (root == NULL)
        return createNode(data);

    if (data < root->data)
        root->left = insert(root->left, data);

    else if (data > root->data)
        root->right = insert(root->right, data);

    return root;
}

// 3. Create Double Threads
void createThreads(struct Node *root) {
    static struct Node *previous = NULL;

    if (root == NULL)
        return;

    createThreads(root->left);

    if (root->left == NULL) {
        root->left = previous;
        root->ltag = 1;
    }

    if (previous != NULL &&
        previous->right == NULL) {
        previous->right = root;
        previous->rtag = 1;
    }

    previous = root;

    createThreads(root->right);
}

// 4. Find Leftmost Node
struct Node* leftMost(struct Node *node) {
    if (node == NULL)
        return NULL;

    while (node->ltag == 0 && node->left != NULL)
        node = node->left;

    return node;
}

// 5. Inorder Traversal
void inorder(struct Node *root) {
    struct Node *current = leftMost(root);

    while (current != NULL) {
        printf("%d ", current->data);

        if (current->rtag == 1)
            current = current->right;
        else
            current = leftMost(current->right);
    }
}

// 6. Inorder Successor
struct Node* inorderSuccessor(struct Node *node) {
    if (node->rtag == 1)
        return node->right;

    return leftMost(node->right);
}

// 7. Inorder Predecessor
struct Node* inorderPredecessor(struct Node *node) {
    if (node->ltag == 1)
        return node->left;

    node = node->left;

    if (node == NULL)
        return NULL;

    while (node->rtag == 0)
        node = node->right;

    return node;
}

// 8. Preorder Traversal
void preorder(struct Node *root) {
    struct Node *current = root;

    while (current != NULL) {
        printf("%d ", current->data);

        if (current->ltag == 0)
            current = current->left;
        else if (current->rtag == 0)
            current = current->right;
        else {
            while (current != NULL &&
                   current->rtag == 1)
                current = current->right;

            if (current != NULL)
                current = current->right;
        }
    }
}

// 9. Display Tree
void display(struct Node *root) {
    printf("\nInorder Traversal: ");
    inorder(root);

    printf("\nPreorder Traversal: ");
    preorder(root);

    printf("\n");
}

// Main Function
int main() {
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    createThreads(root);

    display(root);

    return 0;
}
