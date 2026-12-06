#include <iostream>
#include "../avl.h"

static int failures = 0;

static void check(bool condition, const char* message) {
    std::cout << (condition ? "ok    " : "FAIL  ") << message << "\n";
    if (!condition) failures++;
}

int main() {
    AvlNode* sorted = nullptr;
    for (int key = 1; key <= 1000; key++) {
        sorted = avlInsert(sorted, key);
    }
    check(avlHeight(sorted) <= 15, "1000 sorted keys keep AVL height bounded");
    check(avlSearch(sorted, 1) && avlSearch(sorted, 1000),
          "search finds keys at both ends");
    check(!avlSearch(sorted, 1001), "search reports a missing key");

    const int keys[] = {49, 53, 57, 40, 61, 24, 8};
    AvlNode* dryTrace = nullptr;
    for (int i = 0; i < 7; i++) {
        dryTrace = avlInsert(dryTrace, keys[i]);
    }
    bool hasRootAndChildren = dryTrace != nullptr &&
        dryTrace->left != nullptr && dryTrace->right != nullptr;
    check(hasRootAndChildren && dryTrace->key == 53,
          "dry trace has root 53");
    check(hasRootAndChildren && dryTrace->left->key == 40 &&
          dryTrace->right->key == 57, "dry trace has children 40 and 57");
    bool hasLeftShape = hasRootAndChildren &&
        dryTrace->left->left != nullptr && dryTrace->left->right != nullptr &&
        dryTrace->left->left->left != nullptr;
    check(hasLeftShape && dryTrace->left->left->key == 24 &&
          dryTrace->left->right->key == 49 &&
          dryTrace->left->left->left->key == 8,
          "dry trace left subtree contains 24, 49, and 8");
    check(hasRootAndChildren && dryTrace->right->right != nullptr &&
          dryTrace->right->right->key == 61,
          "dry trace has 61 under the right subtree");

    AvlNode* originalRoot = dryTrace;
    dryTrace = avlInsert(dryTrace, 53);
    check(dryTrace == originalRoot, "duplicate insertion leaves the root unchanged");

    AvlNode* single = avlInsert(nullptr, 42);
    check(avlHeight(single) == 1 && avlSearch(single, 42),
          "single-node tree supports height and search");

    avlFree(sorted);
    avlFree(dryTrace);
    avlFree(single);

    std::cout << (failures == 0 ? "ALL PASSED" : "SOME FAILED") << "\n";
    return failures;
}
