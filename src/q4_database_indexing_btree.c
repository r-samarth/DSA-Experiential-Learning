/* Q4: Database Indexing - B-Tree of order 4
   Order 4 means at most 4 children and 3 keys in one node (minimum degree t = 2). */
#include <stdio.h>
#include <stdlib.h>

#define T 2
#define MAX_KEYS (2 * T - 1)
#define MAX_CHILDREN (2 * T)

typedef struct BTreeNode {
    int keys[MAX_KEYS];
    struct BTreeNode *child[MAX_CHILDREN];
    int keyCount;
    int leaf;
} BTreeNode;

BTreeNode *createNode(int leaf) {
    BTreeNode *node = (BTreeNode *)malloc(sizeof(BTreeNode));
    if (!node) { perror("malloc"); exit(EXIT_FAILURE); }
    node->keyCount = 0;
    node->leaf = leaf;
    for (int i = 0; i < MAX_CHILDREN; i++) node->child[i] = NULL;
    return node;
}
void displayTree(BTreeNode *root, int level) {
    if (!root) return;
    printf("Level %d: [", level);
    for (int i = 0; i < root->keyCount; i++)
        printf("%d%s", root->keys[i], i + 1 == root->keyCount ? "" : " | ");
    printf("]\n");
    if (!root->leaf)
        for (int i = 0; i <= root->keyCount; i++) displayTree(root->child[i], level + 1);
}
void traverse(BTreeNode *root) {
    if (!root) return;
    int i;
    for (i = 0; i < root->keyCount; i++) {
        if (!root->leaf) traverse(root->child[i]);
        printf("%d ", root->keys[i]);
    }
    if (!root->leaf) traverse(root->child[i]);
}
void splitChild(BTreeNode *parent, int index, BTreeNode *fullChild) {
    BTreeNode *right = createNode(fullChild->leaf);
    right->keyCount = T - 1;
    for (int j = 0; j < T - 1; j++)
        right->keys[j] = fullChild->keys[j + T];
    if (!fullChild->leaf)
        for (int j = 0; j < T; j++)
            right->child[j] = fullChild->child[j + T];
    int middleKey = fullChild->keys[T - 1];
    fullChild->keyCount = T - 1;

    for (int j = parent->keyCount; j >= index + 1; j--)
        parent->child[j + 1] = parent->child[j];
    parent->child[index + 1] = right;
    for (int j = parent->keyCount - 1; j >= index; j--)
        parent->keys[j + 1] = parent->keys[j];
    parent->keys[index] = middleKey;
    parent->keyCount++;
    printf("  Split: middle key %d moved to the parent.\n", middleKey);
}
void insertNonFull(BTreeNode *node, int key) {
    int i = node->keyCount - 1;
    if (node->leaf) {
        while (i >= 0 && node->keys[i] > key) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }
        node->keys[i + 1] = key;
        node->keyCount++;
    } else {
        while (i >= 0 && node->keys[i] > key) i--;
        i++;
        if (node->child[i]->keyCount == MAX_KEYS) {
            splitChild(node, i, node->child[i]);
            if (key > node->keys[i]) i++;
        }
        insertNonFull(node->child[i], key);
    }
}
BTreeNode *insert(BTreeNode *root, int key) {
    if (!root) {
        root = createNode(1);
        root->keys[0] = key;
        root->keyCount = 1;
        return root;
    }
    if (root->keyCount == MAX_KEYS) {
        BTreeNode *newRoot = createNode(0);
        newRoot->child[0] = root;
        splitChild(newRoot, 0, root);
        int i = key > newRoot->keys[0] ? 1 : 0;
        insertNonFull(newRoot->child[i], key);
        return newRoot;
    }
    insertNonFull(root, key);
    return root;
}
int findKey(BTreeNode *node, int key) {
    int index = 0;
    while (index < node->keyCount && node->keys[index] < key) index++;
    return index;
}
int search(BTreeNode *root, int key) {
    if (!root) return 0;
    int i = findKey(root, key);
    if (i < root->keyCount && root->keys[i] == key) return 1;
    if (root->leaf) return 0;
    return search(root->child[i], key);
}
int getPredecessor(BTreeNode *node, int index) {
    BTreeNode *current = node->child[index];
    while (!current->leaf) current = current->child[current->keyCount];
    return current->keys[current->keyCount - 1];
}
int getSuccessor(BTreeNode *node, int index) {
    BTreeNode *current = node->child[index + 1];
    while (!current->leaf) current = current->child[0];
    return current->keys[0];
}
void removeFromLeaf(BTreeNode *node, int index) {
    for (int i = index + 1; i < node->keyCount; i++)
        node->keys[i - 1] = node->keys[i];
    node->keyCount--;
}
void mergeChildren(BTreeNode *node, int index) {
    BTreeNode *left = node->child[index];
    BTreeNode *right = node->child[index + 1];
    left->keys[T - 1] = node->keys[index];
    for (int i = 0; i < right->keyCount; i++)
        left->keys[i + T] = right->keys[i];
    if (!left->leaf)
        for (int i = 0; i <= right->keyCount; i++)
            left->child[i + T] = right->child[i];
    left->keyCount += right->keyCount + 1;
    for (int i = index + 1; i < node->keyCount; i++)
        node->keys[i - 1] = node->keys[i];
    for (int i = index + 2; i <= node->keyCount; i++)
        node->child[i - 1] = node->child[i];
    node->keyCount--;
    free(right);
}
void borrowFromPrevious(BTreeNode *node, int index) {
    BTreeNode *child = node->child[index];
    BTreeNode *sibling = node->child[index - 1];
    for (int i = child->keyCount - 1; i >= 0; i--)
        child->keys[i + 1] = child->keys[i];
    if (!child->leaf)
        for (int i = child->keyCount; i >= 0; i--)
            child->child[i + 1] = child->child[i];
    child->keys[0] = node->keys[index - 1];
    if (!child->leaf) child->child[0] = sibling->child[sibling->keyCount];
    node->keys[index - 1] = sibling->keys[sibling->keyCount - 1];
    child->keyCount++;
    sibling->keyCount--;
}
void borrowFromNext(BTreeNode *node, int index) {
    BTreeNode *child = node->child[index];
    BTreeNode *sibling = node->child[index + 1];
    child->keys[child->keyCount] = node->keys[index];
    if (!child->leaf) child->child[child->keyCount + 1] = sibling->child[0];
    node->keys[index] = sibling->keys[0];
    for (int i = 1; i < sibling->keyCount; i++)
        sibling->keys[i - 1] = sibling->keys[i];
    if (!sibling->leaf)
        for (int i = 1; i <= sibling->keyCount; i++)
            sibling->child[i - 1] = sibling->child[i];
    child->keyCount++;
    sibling->keyCount--;
}
void fillChild(BTreeNode *node, int index) {
    if (index > 0 && node->child[index - 1]->keyCount >= T)
        borrowFromPrevious(node, index);
    else if (index < node->keyCount && node->child[index + 1]->keyCount >= T)
        borrowFromNext(node, index);
    else if (index < node->keyCount)
        mergeChildren(node, index);
    else
        mergeChildren(node, index - 1);
}
void removeFromNonLeaf(BTreeNode *node, int index);
void removeKey(BTreeNode *node, int key) {
    int index = findKey(node, key);
    if (index < node->keyCount && node->keys[index] == key) {
        if (node->leaf) removeFromLeaf(node, index);
        else removeFromNonLeaf(node, index);
        return;
    }
    if (node->leaf) return;
    int wasLastChild = (index == node->keyCount);
    if (node->child[index]->keyCount < T) fillChild(node, index);
    if (wasLastChild && index > node->keyCount)
        removeKey(node->child[index - 1], key);
    else
        removeKey(node->child[index], key);
}
void removeFromNonLeaf(BTreeNode *node, int index) {
    int key = node->keys[index];
    if (node->child[index]->keyCount >= T) {
        int predecessor = getPredecessor(node, index);
        node->keys[index] = predecessor;
        removeKey(node->child[index], predecessor);
    } else if (node->child[index + 1]->keyCount >= T) {
        int successor = getSuccessor(node, index);
        node->keys[index] = successor;
        removeKey(node->child[index + 1], successor);
    } else {
        mergeChildren(node, index);
        removeKey(node->child[index], key);
    }
}
BTreeNode *deleteKey(BTreeNode *root, int key) {
    if (!root || !search(root, key)) {
        printf("Key %d was not found.\n", key);
        return root;
    }
    removeKey(root, key);
    if (root->keyCount == 0) {
        BTreeNode *oldRoot = root;
        if (root->leaf) root = NULL;
        else root = root->child[0];
        free(oldRoot);
    }
    return root;
}
void freeTree(BTreeNode *root) {
    if (!root) return;
    if (!root->leaf)
        for (int i = 0; i <= root->keyCount; i++) freeTree(root->child[i]);
    free(root);
}
int main(void) {
    int keys[] = {10,20,30,40,50,60,70,80,90,100};
    BTreeNode *root = NULL;
    printf("DATABASE INDEXING: ORDER-4 B-TREE\n");
    printf("Maximum: 3 keys and 4 children in each node.\n");
    for (int i = 0; i < 10; i++) {
        printf("\nInsert %d\n", keys[i]);
        root = insert(root, keys[i]);
        displayTree(root, 0);
    }
    printf("\nSorted traversal: ");
    traverse(root);
    printf("\nSearch 70: %s\n", search(root, 70) ? "found" : "not found");

    printf("\nDelete 40\n");
    root = deleteKey(root, 40);
    displayTree(root, 0);
    printf("\nDelete 60\n");
    root = deleteKey(root, 60);
    displayTree(root, 0);

    printf("\nFinal sorted keys: ");
    traverse(root);
    printf("\n");
    printf("\nB+ Tree note: B+ Trees keep data entries in linked leaf nodes, making range searches efficient.\n");
    freeTree(root);
    return 0;
}
