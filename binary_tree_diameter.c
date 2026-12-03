
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

int diameter = 0;

struct Node* createNode(int value) {
    struct Node* node = malloc(sizeof(struct Node));

    if (node == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    node->data = value;
    node->left = NULL;
    node->right = NULL;

    return node;
}

// Returns height in number of nodes.
int height(struct Node* root) {
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    int pathLength = leftHeight + rightHeight;

    if (pathLength > diameter)
        diameter = pathLength;

    return 1 + (leftHeight > rightHeight
                ? leftHeight : rightHeight);
}

int main() {
    /*
          1
         / \
        2   3
       / \
      4   5
    */

    struct Node* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);

    height(root);

    printf("Diameter of Binary Tree: %d edges\n", diameter);

    return 0;
}
