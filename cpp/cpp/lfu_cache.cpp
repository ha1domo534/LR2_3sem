#include "lfu_cache.h"

void LfuCache::FreqList::pushFront(Node* n) {
    n->prev = nullptr;
    n->next = head;
    if (head) head->prev = n;
    head = n;
    if (!tail) tail = n;
    size++;
}

void LfuCache::FreqList::unlink(Node* n) {
    if (n->prev) n->prev->next = n->next;
    else head = n->next;
    if (n->next) n->next->prev = n->prev;
    else tail = n->prev;
    n->prev = n->next = nullptr;
    size--;
}

LfuCache::LfuCache(int capacity) : capacity_(capacity > 0 ? capacity : 0) {}

LfuCache::~LfuCache() {
    // Узлы принадлежат спискам частот: удаляем все списки целиком.
    for (int f = 1; buckets_.size() > 0; f++) {
        FreqList** list = buckets_.get(f);
        if (!list) continue;
        Node* p = (*list)->head;
        while (p) {
            Node* next = p->next;
            delete p;
            p = next;
        }
        delete *list;
        buckets_.remove(f);
    }
}

LfuCache::FreqList* LfuCache::listFor(int freq) {
    FreqList** existing = buckets_.get(freq);
    if (existing) return *existing;
    FreqList* list = new FreqList();
    buckets_.put(freq, list);
    return list;
}

void LfuCache::touch(Node* n) {
    FreqList* oldList = listFor(n->freq);
    oldList->unlink(n);
    if (oldList->size == 0) {
        buckets_.remove(n->freq);
        delete oldList;
        if (minFreq_ == n->freq) minFreq_++;
    }
    n->freq++;
    listFor(n->freq)->pushFront(n);
}

long long LfuCache::get(long long key) {
    Node** found = keys_.get(key);
    if (!found) return -1;
    touch(*found);
    return (*found)->value;
}

void LfuCache::set(long long key, long long value) {
    if (capacity_ == 0) return;
    if (Node** found = keys_.get(key)) {
        (*found)->value = value;
        touch(*found);
        return;
    }
    if (keys_.size() == capacity_) {
        FreqList* victims = listFor(minFreq_);
        Node* victim = victims->tail;
        victims->unlink(victim);
        if (victims->size == 0) {
            buckets_.remove(minFreq_);
            delete victims;
        }
        keys_.remove(victim->key);
        delete victim;
    }
    Node* n = new Node{key, value, 1, nullptr, nullptr};
    keys_.put(key, n);
    listFor(1)->pushFront(n);
    minFreq_ = 1;
}

int LfuCache::size() const {
    return keys_.size();
}

int LfuCache::capacity() const {
    return capacity_;
}
