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

static void avlUpdateHeight(AvlNode* n) {
    int leftHeight = avlHeight(n->left);
    int rightHeight = avlHeight(n->right);
    int largerHeight = leftHeight;
    if (rightHeight > largerHeight) {
        largerHeight = rightHeight;
    }
    n->height = 1 + largerHeight;
}

int avlHeight(const AvlNode* n) {
    if (n == nullptr) {
        return 0;
    }
    return n->height;
}

int avlBalance(const AvlNode* n) {
    if (n == nullptr) {
        return 0;
    }
    return avlHeight(n->left) - avlHeight(n->right);
}

AvlNode* rotateRight(AvlNode* y) {
    AvlNode* x = y->left;
    y->left = x->right;
    x->right = y;
    avlUpdateHeight(y);
    avlUpdateHeight(x);
    return x;
}

AvlNode* rotateLeft(AvlNode* x) {
    AvlNode* y = x->right;
    x->right = y->left;
    y->left = x;
    avlUpdateHeight(x);
    avlUpdateHeight(y);
    return y;
}

AvlNode* avlInsert(AvlNode* root, int key) {
    if (root == nullptr) {
        AvlNode* node = new AvlNode;
        node->key = key;
        node->height = 1;
        node->left = nullptr;
        node->right = nullptr;
        return node;
    }

    // Count one comparison for each visited node.
    ++avlCompareCount;
    if (key < root->key) {
        root->left = avlInsert(root->left, key);
    } else if (key > root->key) {
        root->right = avlInsert(root->right, key);
    } else {
        return root;
    }

    avlUpdateHeight(root);
    int balance = avlBalance(root);

    if (balance > 1) {
        if (avlBalance(root->left) >= 0) {
            return rotateRight(root);
        }
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    if (balance < -1) {
        if (avlBalance(root->right) <= 0) {
            return rotateLeft(root);
        }
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

bool avlSearch(const AvlNode* root, int key) {
    const AvlNode* current = root;
    while (current != nullptr) {
        ++avlCompareCount;
        if (key == current->key) {
            return true;
        }
        if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return false;
}

void avlFree(AvlNode* root) {
    if (root == nullptr) {
        return;
    }
    avlFree(root->left);
    avlFree(root->right);
    delete root;
}

#endif
