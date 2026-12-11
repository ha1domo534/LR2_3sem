

#include "hash_tables.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

struct LongestSubstring {
    int length = 0;
    int start = 0;
};

template <typename Table>
LongestSubstring longestUniqueSubstring(const std::string& s) {
    Table lastSeen;
    LongestSubstring best;
    int left = 0;
    for (int i = 0; i < static_cast<int>(s.size()); i++) {
        char c = s[i];
        if (int* prev = lastSeen.get(c)) {
            if (*prev >= left) left = *prev + 1;
            *prev = i;
        } else {
            lastSeen.put(c, i);
        }
        if (i - left + 1 > best.length) {
            best.length = i - left + 1;
            best.start = left;
        }
    }
    return best;
}

void printSubstring(const std::string& s) {
    LongestSubstring chain = longestUniqueSubstring<ChainHashTable<char, int>>(s);
    LongestSubstring cuckoo = longestUniqueSubstring<CuckooHashTable<char, int>>(s);
    if (chain.length != cuckoo.length) {
        std::cerr << "Внутренняя ошибка: таблицы дали разный результат\n";
    }
    std::cout << "Ввод: \"" << s << "\"\nВывод: " << chain.length;
    if (chain.length > 0) std::cout << " (" << s.substr(chain.start, chain.length) << ")";
    std::cout << "\n";
}

struct Measurement {
    double insertMs = 0;
    double searchHitMs = 0;
    double searchMissMs = 0;
    double probesPerSearch = 0;
    long long rehashes = 0;
    long long evictions = 0;
    double loadFactor = 0;
    int longestChain = 0;
};

std::vector<std::string> makeKeys(int n, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::vector<std::string> keys;
    keys.reserve(n);
    for (int i = 0; i < n; i++) keys.push_back("key_" + std::to_string(rng()));
    return keys;
}

template <typename Table>
Measurement measure(const std::vector<std::string>& keys, const std::vector<std::string>& missing) {
    using Clock = std::chrono::steady_clock;
    Measurement m;
    Table table;

    auto t0 = Clock::now();
    for (size_t i = 0; i < keys.size(); i++) table.put(keys[i], static_cast<int>(i));
    auto t1 = Clock::now();

    long long probesBefore = table.stats().probes;
    long long found = 0;
    for (const std::string& k : keys) found += table.contains(k) ? 1 : 0;
    auto t2 = Clock::now();
    long long hitProbes = table.stats().probes - probesBefore;
    for (const std::string& k : missing) found += table.contains(k) ? 1 : 0;
    auto t3 = Clock::now();

    if (found != static_cast<long long>(keys.size())) std::cerr << "Ошибка: найдено " << found << " ключей\n";

    auto ms = [](auto a, auto b) { return std::chrono::duration<double, std::milli>(b - a).count(); };
    m.insertMs = ms(t0, t1);
    m.searchHitMs = ms(t1, t2);
    m.searchMissMs = ms(t2, t3);
    m.probesPerSearch = static_cast<double>(hitProbes) / static_cast<double>(keys.size());
    m.rehashes = table.stats().rehashes;
    m.evictions = table.stats().evictions;
    m.loadFactor = table.loadFactor();
    if constexpr (std::is_same_v<Table, ChainHashTable<std::string, int>>) m.longestChain = table.longestChain();
    return m;
}

void analysis(const std::vector<int>& sizes) {
    std::cout << "Эмпирический анализ: метод цепочек и хеширование кукушки\n";
    std::cout << "N        Метод       Вставка,мс    Поиск+,мс    Поиск-,мс Проб/поиск  Перестр.   "
                 "Вытесн. Загрузка Макс.цеп.\n";
    for (int n : sizes) {
        std::vector<std::string> keys = makeKeys(n, 2026);
        std::vector<std::string> missing = makeKeys(n, 7);
        auto row = [&](const char* name, const Measurement& m, bool chain) {
            std::cout << std::left << std::setw(9) << n << name << "   " << std::right << std::fixed
                      << std::setprecision(2) << std::setw(12) << m.insertMs << std::setw(13) << m.searchHitMs
                      << std::setw(13) << m.searchMissMs << std::setw(11) << m.probesPerSearch << std::setw(10)
                      << m.rehashes << std::setw(10) << m.evictions << std::setw(9) << m.loadFactor
                      << std::setw(10);
            if (chain) std::cout << m.longestChain;
            else std::cout << "—";
            std::cout << "\n";
        };
        row("цепочки", measure<ChainHashTable<std::string, int>>(keys, missing), true);
        row("кукушка", measure<CuckooHashTable<std::string, int>>(keys, missing), false);
    }
    std::cout << "Поиск+ — поиск существующих ключей, Поиск- — отсутствующих.\n";
}

}  

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);
    if (args.empty()) {
        analysis({1000, 10000, 100000});
        std::cout << "\n";
        printSubstring("abcabcbb");
        printSubstring("bbbbb");
        return 0;
    }
    if (args[0] == "analysis") {
        std::vector<int> sizes;
        for (size_t i = 1; i < args.size(); i++) {
            int n = std::atoi(args[i].c_str());
            if (n <= 0 || n > 5000000) {
                std::cerr << "N должно быть от 1 до 5000000\n";
                return 1;
            }
            sizes.push_back(n);
        }
        if (sizes.empty()) sizes = {1000, 10000, 100000};
        analysis(sizes);
        return 0;
    }
    if (args[0] == "substring") {
        std::string s;
        if (args.size() > 1) s = args[1];
        else std::getline(std::cin, s);
        if (s.size() > 50000) {
            std::cerr << "Длина строки не должна превышать 50000 символов\n";
            return 1;
        }
        printSubstring(s);
        return 0;
    }
    std::cerr << "Использование: " << argv[0] << " analysis [N...] | substring <строка>\n";
    return 1;
}
