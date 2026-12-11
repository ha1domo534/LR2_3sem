#ifndef HASH_TABLES_H
#define HASH_TABLES_H


#include <cstdint>
#include <functional>
#include <string>
#include <utility>

namespace hashing {

inline std::uint64_t mix64(std::uint64_t x) {
    x += 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}

inline std::uint64_t hashKey(const std::string& key, std::uint64_t seed) {
    std::uint64_t h = 1469598103934665603ULL ^ seed;
    for (unsigned char c : key) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    return mix64(h);
}

template <typename T>
std::uint64_t hashKey(const T& key, std::uint64_t seed) {
    return mix64(static_cast<std::uint64_t>(std::hash<T>{}(key)) ^ seed);
}

}  

struct HashStats {
    long long probes = 0;    
    long long rehashes = 0;    
    long long evictions = 0;   
};

template <typename K, typename V>
class ChainHashTable {
public:
    explicit ChainHashTable(int capacity = 16) : capacity_(capacity > 0 ? capacity : 16) {
        buckets_ = new Node*[capacity_]();
    }
    ~ChainHashTable() {
        clear();
        delete[] buckets_;
    }
    ChainHashTable(const ChainHashTable&) = delete;
    ChainHashTable& operator=(const ChainHashTable&) = delete;

    bool put(const K& key, const V& value) {
        Node* n = findNode(key);
        if (n) {
            n->value = value;
            return false;
        }
        if (count_ + 1 > capacity_ * 3 / 4) rehash(capacity_ * 2);
        int idx = index(key);
        buckets_[idx] = new Node{key, value, buckets_[idx]};
        count_++;
        return true;
    }

    V* get(const K& key) {
        Node* n = findNode(key);
        return n ? &n->value : nullptr;
    }

    bool contains(const K& key) { return findNode(key) != nullptr; }

    bool remove(const K& key) {
        int idx = index(key);
        Node* prev = nullptr;
        for (Node* p = buckets_[idx]; p; prev = p, p = p->next) {
            stats_.probes++;
            if (p->key == key) {
                (prev ? prev->next : buckets_[idx]) = p->next;
                delete p;
                count_--;
                return true;
            }
        }
        return false;
    }

    void clear() {
        for (int i = 0; i < capacity_; i++) {
            Node* p = buckets_[i];
            while (p) {
                Node* next = p->next;
                delete p;
                p = next;
            }
            buckets_[i] = nullptr;
        }
        count_ = 0;
    }

    int size() const { return count_; }
    int capacity() const { return capacity_; }
    double loadFactor() const { return static_cast<double>(count_) / capacity_; }
    const HashStats& stats() const { return stats_; }

    int longestChain() const {
        int best = 0;
        for (int i = 0; i < capacity_; i++) {
            int len = 0;
            for (Node* p = buckets_[i]; p; p = p->next) len++;
            if (len > best) best = len;
        }
        return best;
    }

private:
    struct Node {
        K key;
        V value;
        Node* next;
    };

    int index(const K& key) const {
        return static_cast<int>(hashing::hashKey(key, 0) % static_cast<std::uint64_t>(capacity_));
    }

    Node* findNode(const K& key) {
        for (Node* p = buckets_[index(key)]; p; p = p->next) {
            stats_.probes++;
            if (p->key == key) return p;
        }
        stats_.probes++;
        return nullptr;
    }

    void rehash(int newCapacity) {
        stats_.rehashes++;
        Node** old = buckets_;
        int oldCapacity = capacity_;
        capacity_ = newCapacity;
        buckets_ = new Node*[capacity_]();
        for (int i = 0; i < oldCapacity; i++) {
            Node* p = old[i];
            while (p) {
                Node* next = p->next;
                int idx = index(p->key);
                p->next = buckets_[idx];
                buckets_[idx] = p;
                p = next;
            }
        }
        delete[] old;
    }

    Node** buckets_;
    int capacity_;
    int count_ = 0;
    HashStats stats_;
};

template <typename K, typename V>
class CuckooHashTable {
public:
    explicit CuckooHashTable(int capacity = 16) : capacity_(capacity > 0 ? capacity : 16) {
        allocate();
    }
    ~CuckooHashTable() { release(); }
    CuckooHashTable(const CuckooHashTable&) = delete;
    CuckooHashTable& operator=(const CuckooHashTable&) = delete;

    bool put(const K& key, const V& value) {
        if (V* existing = get(key)) {
            *existing = value;
            return false;
        }
        if (count_ + 1 > capacity_) rehash(capacity_ * 2);
        Slot item{key, value, true};
        while (!place(item)) rehash(capacity_ * 2);
        count_++;
        return true;
    }

    V* get(const K& key) {
        Slot& a = table1_[index1(key)];
        stats_.probes++;
        if (a.used && a.key == key) return &a.value;
        Slot& b = table2_[index2(key)];
        stats_.probes++;
        if (b.used && b.key == key) return &b.value;
        return nullptr;
    }

    bool contains(const K& key) { return get(key) != nullptr; }

    bool remove(const K& key) {
        Slot& a = table1_[index1(key)];
        if (a.used && a.key == key) {
            a.used = false;
            count_--;
            return true;
        }
        Slot& b = table2_[index2(key)];
        if (b.used && b.key == key) {
            b.used = false;
            count_--;
            return true;
        }
        return false;
    }

    int size() const { return count_; }
    int capacity() const { return 2 * capacity_; }
    double loadFactor() const { return static_cast<double>(count_) / (2.0 * capacity_); }
    const HashStats& stats() const { return stats_; }

private:
    struct Slot {
        K key{};
        V value{};
        bool used = false;
    };

    int index1(const K& key) const {
        return static_cast<int>(hashing::hashKey(key, seed_) % static_cast<std::uint64_t>(capacity_));
    }
    int index2(const K& key) const {
        return static_cast<int>(hashing::hashKey(key, seed_ * 31 + 0x5bd1e995ULL) %
                                static_cast<std::uint64_t>(capacity_));
    }

    bool place(Slot& item) {
        int maxKicks = 32;
        for (int kick = 0; kick < maxKicks; kick++) {
            Slot& a = table1_[index1(item.key)];
            stats_.probes++;
            if (!a.used) {
                a = item;
                return true;
            }
            std::swap(a, item);
            stats_.evictions++;
            Slot& b = table2_[index2(item.key)];
            stats_.probes++;
            if (!b.used) {
                b = item;
                return true;
            }
            std::swap(b, item);
            stats_.evictions++;
        }
        return false;
    }

    void rehash(int newCapacity) {
        Slot* old1 = table1_;
        Slot* old2 = table2_;
        int oldCapacity = capacity_;
        capacity_ = newCapacity;
        while (true) {
            stats_.rehashes++;
            seed_ = hashing::mix64(seed_ + 1); 
            allocate();
            bool ok = true;
            for (int i = 0; i < oldCapacity && ok; i++) {
                for (Slot* s : {&old1[i], &old2[i]}) {
                    if (!s->used) continue;
                    Slot item = *s;
                    if (!place(item)) {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok) break;
            release();
            capacity_ *= 2;
        }
        delete[] old1;
        delete[] old2;
    }

    void allocate() {
        table1_ = new Slot[capacity_];
        table2_ = new Slot[capacity_];
    }

    void release() {
        delete[] table1_;
        delete[] table2_;
    }

    Slot* table1_ = nullptr;
    Slot* table2_ = nullptr;
    int capacity_;
    int count_ = 0;
    std::uint64_t seed_ = 0x2545F4914F6CDD1DULL;
    HashStats stats_;
};

#endif
