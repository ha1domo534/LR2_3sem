#ifndef COMPLETE_TREE_H
#define COMPLETE_TREE_H

#include <iostream>
#include <string>

struct CompleteBinaryTree {
private:
    struct Node {
        std::string val;
        Node* left;
        Node* right;
        Node(const std::string& v) : val(v), left(nullptr), right(nullptr) {}
    };
    
    Node* root;
    int cnt;

    void destroyTree(Node* node);
    Node* findNodePtr(Node* node, const std::string& x);

public:
    CompleteBinaryTree();
    ~CompleteBinaryTree();

    void insert(const std::string& x);
    bool find(const std::string& x);
    bool check();
    int size();
    void print();
    
    std::string* all();
    void setAll(const std::string* v, int n);
    
    bool forceInsert(const std::string& parentVal, char side, const std::string& childVal);
};

#endif