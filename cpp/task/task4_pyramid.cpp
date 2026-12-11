
#include "array.h"
#include "hash_tables.h"

#include <iostream>
#include <string>

namespace {

bool readNumber(long long& out, long long minValue, long long maxValue) {
    std::string token;
    if (!(std::cin >> token)) return false;
    if (token.empty() || token.size() > 12) return false;
    for (char c : token) {
        if (c < '0' || c > '9') return false;
    }
    out = std::stoll(token);
    return out >= minValue && out <= maxValue;
}

}  

int main() {
    long long n = 0;
    if (!readNumber(n, 1, 100000)) {
        std::cerr << "Ошибка: N должно быть целым числом от 1 до 100000\n";
        return 1;
    }

    Array blocks;
    for (long long i = 0; i < n; i++) {
        long long w = 0, h = 0;
        if (!readNumber(w, 1, 1000000000LL) || !readNumber(h, 1, 1000000000LL)) {
            std::cerr << "Ошибка: блок " << i + 1 << " — ожидаются два натуральных числа до 10^9\n";
            return 1;
        }
        blocks.push_back(std::to_string(w) + " " + std::to_string(h));
    }

    ChainHashTable<long long, long long> bestByWidth;
    for (int i = 0; i < blocks.size(); i++) {
        std::string block = blocks.get(i);
        size_t space = block.find(' ');
        long long w = std::stoll(block.substr(0, space));
        long long h = std::stoll(block.substr(space + 1));
        long long* best = bestByWidth.get(w);
        if (!best) bestByWidth.put(w, h);
        else if (h > *best) *best = h;
    }

    long long total = 0;
    for (int i = 0; i < blocks.size(); i++) {
        std::string block = blocks.get(i);
        long long w = std::stoll(block.substr(0, block.find(' ')));
        if (long long* best = bestByWidth.get(w)) {
            total += *best;
            bestByWidth.remove(w);   
        }
    }
    std::cout << total << "\n";
    return 0;
}
