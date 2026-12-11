
#include "hashset.h"
#include <vector> 

HashSet::HashSet(int cap) {
    capacity = cap > 0 ? cap : 16;
    count = 0;
    table = new Node*[capacity];
    for (int i = 0; i < capacity; i++) {
        table[i] = nullptr;
    }
}

HashSet::~HashSet() {
    for (int i = 0; i < capacity; i++) {
        Node* p = table[i];
        while (p) {
            Node* t = p;
            p = p->next;
            delete t;
        }
    }
    delete[] table;
}

int HashSet::hash(const std::string& key) const {
    unsigned int h = 2166136261u;
    for (unsigned char c : key) {
        h ^= c;
        h *= 16777619u;
    }
    return static_cast<int>(h % static_cast<unsigned int>(capacity));
}

void HashSet::rehash(int newCapacity) {
    Node** old = table;
    int oldCapacity = capacity;
    capacity = newCapacity;
    table = new Node*[capacity];
    for (int i = 0; i < capacity; i++) table[i] = nullptr;
    for (int i = 0; i < oldCapacity; i++) {
        Node* p = old[i];
        while (p) {
            Node* next = p->next;
            int idx = hash(p->key);
            p->next = table[idx];
            table[idx] = p;
            p = next;
        }
    }
    delete[] old;
}

int HashSet::size() const {
    return count;
}

void HashSet::add(const std::string& key) {
    if (contains(key)) return;
    if (count + 1 > capacity * 3 / 4) rehash(capacity * 2);
    int idx = hash(key);
    Node* n = new Node(key);
    n->next = table[idx];
    table[idx] = n;
    count++;
}

void HashSet::remove(const std::string& key) {
    int idx = hash(key);
    Node* p = table[idx];
    Node* prev = nullptr;
    while (p) {
        if (p->key == key) {
            if (prev) prev->next = p->next;
            else table[idx] = p->next;
            delete p;
            count--;
            return;
        }
        prev = p;
        p = p->next;
    }
}

bool HashSet::contains(const std::string& key) const {
    int idx = hash(key);
    Node* p = table[idx];
    while (p) {
        if (p->key == key) return true;
        p = p->next;
    }
    return false;
}

void HashSet::print() {
    for (int i = 0; i < capacity; i++) {
        Node* p = table[i];
        while (p) {
            std::cout << p->key << " ";
            p = p->next;
        }
    }
    std::cout << "\n";
}

std::string* HashSet::all() {
    std::string* arr = new std::string[count];
    int idx = 0;
    for (int i = 0; i < capacity; i++) {
        Node* p = table[i];
        while (p) {
            arr[idx++] = p->key;
            p = p->next;
        }
    }
    return arr;
}

void HashSet::setAll(const std::string* v, int n) {
    for (int i = 0; i < capacity; i++) {
        Node* p = table[i];
        while (p) { Node* t = p; p = p->next; delete t; }
        table[i] = nullptr;
    }
    count = 0;
    for (int i = 0; i < n; i++) {
        add(v[i]);
    }
}