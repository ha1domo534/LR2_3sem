#include "complete_tree.h"
#include <queue>

CompleteBinaryTree::CompleteBinaryTree() : root(nullptr), cnt(0) {}

CompleteBinaryTree::~CompleteBinaryTree() {
    destroyTree(root);
}

void CompleteBinaryTree::destroyTree(Node* node) {
    if (!node) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

CompleteBinaryTree::Node* CompleteBinaryTree::findNodePtr(Node* node, const std::string& x) {
    if (!node) return nullptr;
    if (node->val == x) return node;
    Node* leftRes = findNodePtr(node->left, x);
    if (leftRes) return leftRes;
    return findNodePtr(node->right, x);
}

void CompleteBinaryTree::insert(const std::string& x) {
    Node* newNode = new Node(x);
    cnt++; 
    if (cnt == 1) { root = newNode; return; }
    Node* current = root;
    int index = cnt;
    int bit = 1;
    while (bit <= index) bit <<= 1;
    bit >>= 2;
    while (bit > 0) {
        if (index & bit) {
            if (!current->right) { current->right = newNode; return; }
            current = current->right;
        } else {
            if (!current->left) { current->left = newNode; return; }
            current = current->left;
        }
        bit >>= 1;
    }
}

bool CompleteBinaryTree::forceInsert(const std::string& parentVal, char side, const std::string& childVal) {
    Node* parent = findNodePtr(root, parentVal);
    if (!parent) return false;
    if (side == 'L' && !parent->left) { parent->left = new Node(childVal); cnt++; return true; }
    if (side == 'R' && !parent->right) { parent->right = new Node(childVal); cnt++; return true; }
    return false;
}

bool CompleteBinaryTree::find(const std::string& x) {
    return findNodePtr(root, x) != nullptr;
}

bool CompleteBinaryTree::check() {
    if (!root) return true;
    std::queue<Node*> q;
    q.push(root);
    bool seenEmpty = false;
    while (!q.empty()) {
        Node* current = q.front(); q.pop();
        if (current->left) {
            if (seenEmpty) return false;
            q.push(current->left);
        } else seenEmpty = true;
        if (current->right) {
            if (seenEmpty) return false;
            q.push(current->right);
        } else seenEmpty = true;
    }
    return true;
}

int CompleteBinaryTree::size() { return cnt; }

void CompleteBinaryTree::print() {
    if (!root) { std::cout << "Tree is empty\n"; return; }
    std::queue<Node*> q;
    q.push(root);
    int level = 0, nodesInCurrentLevel = 1;
    std::cout << "Levels:\n";
    while (!q.empty()) {
        std::cout << "  L" << level << ": ";
        int nodesInNextLevel = 0;
        for (int i = 0; i < nodesInCurrentLevel; i++) {
            Node* current = q.front(); q.pop();
            std::cout << current->val << " ";
            if (current->left) { q.push(current->left); nodesInNextLevel++; }
            if (current->right) { q.push(current->right); nodesInNextLevel++; }
        }
        std::cout << "\n";
        nodesInCurrentLevel = nodesInNextLevel;
        level++;
    }
}

std::string* CompleteBinaryTree::all() {
    if (!root) return nullptr;
    std::queue<Node*> q;
    q.push(root);
    std::vector<std::string> temp;
    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        if (cur == nullptr) { temp.push_back("N"); continue; }
        temp.push_back(cur->val);
        q.push(cur->left);
        q.push(cur->right);
    }
    while (temp.size() >= 2 && temp.back() == "N") temp.pop_back();
    std::string* arr = new std::string[temp.size()];
    for (int i = 0; i < (int)temp.size(); i++) arr[i] = temp[i];
    return arr;
}

void CompleteBinaryTree::setAll(const std::string* v, int n) {
    destroyTree(root);
    root = nullptr; cnt = 0;
    if (n == 0) return;
    root = new Node(v[0]);
    cnt = 1;
    std::queue<Node*> q;
    q.push(root);
    int i = 1;
    while (!q.empty() && i < n) {
        Node* cur = q.front(); q.pop();
        if (i < n && v[i] != "N") { cur->left = new Node(v[i]); q.push(cur->left); cnt++; }
        i++;
        if (i < n && v[i] != "N") { cur->right = new Node(v[i]); q.push(cur->right); cnt++; }
        i++;
    }
}