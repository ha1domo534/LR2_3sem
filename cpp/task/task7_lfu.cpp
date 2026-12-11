

#include "lfu_cache.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

bool parseInt(const std::string& token, long long& out) {
    try {
        size_t used = 0;
        out = std::stoll(token, &used);
        return used == token.size();
    } catch (const std::exception&) {
        return false;
    }
}

}  

int main() {
    std::vector<std::string> tokens;
    for (std::string t; std::cin >> t;) {
        while (!t.empty() && (t.back() == ',' || t.back() == '.')) t.pop_back();
        if (t.empty() || t == "=" || t == "cap" || t == "Q" || t == "Queries") continue;
        tokens.push_back(t);
    }

    long long cap = 0, q = 0;
    if (tokens.size() < 2 || !parseInt(tokens[0], cap) || !parseInt(tokens[1], q) || cap < 0 || q < 0 ||
        cap > 1000000 || q > 1000000) {
        std::cerr << "Ошибка: ожидаются ёмкость и число запросов\n";
        return 1;
    }

    LfuCache cache(static_cast<int>(cap));
    std::vector<long long> results;
    size_t pos = 2;
    for (long long i = 0; i < q; i++) {
        if (pos >= tokens.size()) {
            std::cerr << "Ошибка: запросов меньше, чем Q = " << q << "\n";
            return 1;
        }
        const std::string& cmd = tokens[pos];
        long long x = 0, y = 0;
        if (cmd == "SET" && pos + 2 < tokens.size() && parseInt(tokens[pos + 1], x) && parseInt(tokens[pos + 2], y)) {
            cache.set(x, y);
            pos += 3;
        } else if (cmd == "GET" && pos + 1 < tokens.size() && parseInt(tokens[pos + 1], x)) {
            results.push_back(cache.get(x));
            pos += 2;
        } else {
            std::cerr << "Ошибка в запросе №" << i + 1 << " («" << cmd << "»)\n";
            return 1;
        }
    }

    for (size_t i = 0; i < results.size(); i++) std::cout << (i ? " " : "") << results[i];
    std::cout << "\n";
    return 0;
}
