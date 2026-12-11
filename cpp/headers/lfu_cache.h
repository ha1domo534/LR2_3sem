#ifndef LFU_CACHE_H
#define LFU_CACHE_H

#include "hash_tables.h"

class LfuCache {
public:
    explicit LfuCache(int capacity);
    ~LfuCache();
    LfuCache(const LfuCache&) = delete;
    LfuCache& operator=(const LfuCache&) = delete;

    void set(long long key, long long value);
    long long get(long long key);   // -1, если ключа нет
    int size() const;
    int capacity() const;

private:
    struct Node {
        long long key;
        long long value;
        int freq;
        Node* prev;
        Node* next;
    };

    // Двусвязный список узлов одной частоты.
    struct FreqList {
        Node* head = nullptr;
        Node* tail = nullptr;
        int size = 0;
        void pushFront(Node* n);
        void unlink(Node* n);
    };

    void touch(Node* n);              // увеличить частоту узла
    FreqList* listFor(int freq);

    int capacity_;
    int minFreq_ = 0;
    ChainHashTable<long long, Node*> keys_;
    ChainHashTable<int, FreqList*> buckets_;
};

#endif
