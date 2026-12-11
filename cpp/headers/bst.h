#ifndef BST_H
#define BST_H

struct BinarySearchTree {
private:
    struct Node {
        long long val;
        Node* left;
        Node* right;
        explicit Node(long long v) : val(v), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int cnt;
    int maxDepth;   

    void destroy(Node* node);
    int heightRec(const Node* node) const;

public:
    BinarySearchTree();
    ~BinarySearchTree();
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    int insert(long long x);
    bool contains(long long x) const;
    int size() const;
    int height() const;        
    int heightRecursive() const;   
};

#endif
