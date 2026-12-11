#include "bst.h"

BinarySearchTree::BinarySearchTree() : root(nullptr), cnt(0), maxDepth(0) {}

BinarySearchTree::~BinarySearchTree() {
    destroy(root);
}

void BinarySearchTree::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

int BinarySearchTree::insert(long long x) {
    if (!root) {
        root = new Node(x);
        cnt = 1;
        maxDepth = 1;
        return 1;
    }
    Node* cur = root;
    int depth = 1;
    while (true) {
        if (x == cur->val) return 0;
        Node*& next = x < cur->val ? cur->left : cur->right;
        depth++;
        if (!next) {
            next = new Node(x);
            cnt++;
            if (depth > maxDepth) maxDepth = depth;
            return depth;
        }
        cur = next;
    }
}

bool BinarySearchTree::contains(long long x) const {
    const Node* cur = root;
    while (cur) {
        if (x == cur->val) return true;
        cur = x < cur->val ? cur->left : cur->right;
    }
    return false;
}

int BinarySearchTree::size() const {
    return cnt;
}

int BinarySearchTree::height() const {
    return maxDepth;
}

int BinarySearchTree::heightRec(const Node* node) const {
    if (!node) return 0;
    int l = heightRec(node->left);
    int r = heightRec(node->right);
    return 1 + (l > r ? l : r);
}

int BinarySearchTree::heightRecursive() const {
    return heightRec(root);
}
