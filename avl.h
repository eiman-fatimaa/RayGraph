// avl.h - OWNER: P2. Own AVL tree of visited-state keys (insert, search, free only).
#ifndef AVL_H
#define AVL_H

struct AvlNode {
	int key;             // (row * cols + col) * 4 + dir
	int height;          // leaf = 1, empty tree = 0
	AvlNode* left;
	AvlNode* right;
};

long avlCompareCount = 0;   // increment on every key comparison (P4 uses it for the comparison slide)

int avlHeight(const AvlNode* n);                 // 0 for nullptr
int avlBalance(const AvlNode* n);                // height(left) - height(right)
AvlNode* rotateRight(AvlNode* y);                 // LL case, returns new subtree root
AvlNode* rotateLeft(AvlNode* x);                  // RR case, returns new subtree root
AvlNode* avlInsert(AvlNode* root, int key);       // returns new root; duplicate key is ignored
bool avlSearch(const AvlNode* root, int key);     // true if key is in the tree
void avlFree(AvlNode* root);                      // post-order delete of every node

// ---- P2: write the function bodies below ----

#endif
