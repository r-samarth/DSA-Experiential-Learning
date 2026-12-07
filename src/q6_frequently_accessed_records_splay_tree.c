/* Q6: Frequently Accessed Records - BST and Splay Tree
   Inserts the same keys into both trees, then searches 25, 75 and 125. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

int rotationCount = 0;

Node *newNode(int key) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) { perror("malloc"); exit(EXIT_FAILURE); }
    p->key = key; p->left = p->right = NULL; return p;
}
Node *bstInsert(Node *root, int key) {
    if (!root) return newNode(key);
    if (key < root->key) root->left = bstInsert(root->left, key);
    else if (key > root->key) root->right = bstInsert(root->right, key);
    return root;
}
int bstSearch(Node *root, int key) {
    while (root) {
        if (key == root->key) return 1;
        root = key < root->key ? root->left : root->right;
    }
    return 0;
}
Node *rotateRight(Node *root) {
    Node *newRoot = root->left;
    root->left = newRoot->right;
    newRoot->right = root;
    rotationCount++;
    return newRoot;
}
Node *rotateLeft(Node *root) {
    Node *newRoot = root->right;
    root->right = newRoot->left;
    newRoot->left = root;
    rotationCount++;
    return newRoot;
}
/* Splay moves the requested key, or the last visited key, toward the root. */
Node *splay(Node *root, int key) {
    if (!root || root->key == key) return root;

    if (key < root->key) {
        if (!root->left) return root;
        if (key < root->left->key) {                 /* Left-Left: Zig-Zig */
            root->left->left = splay(root->left->left, key);
            root = rotateRight(root);
        } else if (key > root->left->key) {          /* Left-Right: Zig-Zag */
            root->left->right = splay(root->left->right, key);
            if (root->left->right) root->left = rotateLeft(root->left);
        }
        return root->left ? rotateRight(root) : root; /* Final Zig */
    }

    if (!root->right) return root;
    if (key > root->right->key) {                    /* Right-Right: Zig-Zig */
        root->right->right = splay(root->right->right, key);
        root = rotateLeft(root);
    } else if (key < root->right->key) {              /* Right-Left: Zig-Zag */
        root->right->left = splay(root->right->left, key);
        if (root->right->left) root->right = rotateRight(root->right);
    }
    return root->right ? rotateLeft(root) : root;     /* Final Zig */
}
Node *splayInsert(Node *root, int key) {
    if (!root) return newNode(key);
    root = splay(root, key);
    if (root->key == key) return root;
    Node *p = newNode(key);
    if (key < root->key) {
        p->left = root->left;
        p->right = root;
        root->left = NULL;
    } else {
        p->right = root->right;
        p->left = root;
        root->right = NULL;
    }
    return p;
}
int height(Node *root) {
    if (!root) return 0;
    int left = height(root->left), right = height(root->right);
    return 1 + (left > right ? left : right);
}
void display(Node *root, int level) {
    if (!root) return;
    printf("Level %d: %d\n", level, root->key);
    display(root->left, level + 1);
    display(root->right, level + 1);
}
void freeTree(Node *root) {
    if (!root) return;
    freeTree(root->left); freeTree(root->right); free(root);
}
int main(void) {
    int keys[] = {100,50,150,25,75,125,175};
    int searches[] = {25,75,125};
    Node *bst = NULL, *splayRoot = NULL;

    printf("FREQUENTLY ACCESSED RECORDS: BST AND SPLAY TREE\n");
    printf("Insertion keys: 100, 50, 150, 25, 75, 125, 175\n");
    for (int i = 0; i < 7; i++) {
        bst = bstInsert(bst, keys[i]);
        splayRoot = splayInsert(splayRoot, keys[i]);
    }

    printf("\nOrdinary BST after insertion:\n");
    display(bst, 0);
    printf("BST height: %d\n", height(bst));

    printf("\nSplay tree after insertion:\n");
    display(splayRoot, 0);
    printf("Splay tree height: %d\n", height(splayRoot));

    for (int i = 0; i < 3; i++) {
        int key = searches[i];
        printf("\n================================\nSearch key %d\n", key);
        printf("Ordinary BST: %s (tree does not change).\n",
               bstSearch(bst, key) ? "found" : "not found");
        rotationCount = 0;
        splayRoot = splay(splayRoot, key);
        printf("Splay tree: %s; rotations performed: %d\n",
               splayRoot && splayRoot->key == key ? "found" : "not found",
               rotationCount);
        display(splayRoot, 0);
        printf("Current splay tree height: %d\n", height(splayRoot));
    }

    printf("\nNote: A splay search moves the accessed key near the root.\n");
    printf("A frequently used key can therefore be quicker to find again.\n");
    freeTree(bst); freeTree(splayRoot);
    return 0;
}
