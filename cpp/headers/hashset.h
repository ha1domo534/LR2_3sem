
#ifndef HASHSET_H
#define HASHSET_H

#include <iostream>
#include <string>

struct HashSet {
private:
    struct Node {
        std::string key;
        Node* next;
        Node(const std::string& k) : key(k), next(nullptr) {}
    };
    
    Node** table; 
    int capacity;
    int count;

    int hash(const std::string& key) const;
    void rehash(int newCapacity);  
public:
    HashSet(int cap = 100);
    ~HashSet();
    HashSet(const HashSet&) = delete;
    HashSet& operator=(const HashSet&) = delete;
    
    void add(const std::string& key);
    void remove(const std::string& key);
    bool contains(const std::string& key) const;
    int size() const;               // ЛР2
    void print();
    std::string* all();
    void setAll(const std::string* v, int n);
};

#endif