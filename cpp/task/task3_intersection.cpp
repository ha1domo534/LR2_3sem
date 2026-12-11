
#include "hashset.h"

#include <cctype>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {

struct Subset {
    std::vector<std::string> items;   
    std::unique_ptr<HashSet> set;
};

bool parse(const std::string& text, std::vector<Subset>& subsets, std::string& error) {
    int depth = 0;
    std::string number;
    auto flush = [&]() {
        if (!number.empty()) {
            Subset& s = subsets.back();
            if (!s.set->contains(number)) {
                s.set->add(number);
                s.items.push_back(number);
            }
            number.clear();
        }
    };
    for (char c : text) {
        if (c == '{') {
            depth++;
            if (depth == 2) subsets.push_back({{}, std::make_unique<HashSet>()});
            if (depth > 2) {
                error = "слишком глубокая вложенность скобок";
                return false;
            }
        } else if (c == '}') {
            if (depth == 2) flush();
            depth--;
            if (depth < 0) {
                error = "лишняя закрывающая скобка";
                return false;
            }
        } else if (std::isdigit(static_cast<unsigned char>(c))) {
            if (depth != 2) {
                error = "число вне подмножества";
                return false;
            }
            number += c;
        } else if (c == ',' || std::isspace(static_cast<unsigned char>(c))) {
            if (depth == 2) flush();
        } else {
            error = std::string("недопустимый символ '") + c + "'";
            return false;
        }
    }
    if (depth != 0) {
        error = "скобки не сбалансированы";
        return false;
    }
    if (subsets.size() < 2) {
        error = "нужно хотя бы два подмножества";
        return false;
    }
    return true;
}

std::string format(const Subset& s) {
    std::string out = "{";
    for (size_t i = 0; i < s.items.size(); i++) out += (i ? ", " : "") + s.items[i];
    return out + "}";
}

} 

int main(int argc, char* argv[]) {
    std::string text;
    if (argc > 1) {
        for (int i = 1; i < argc; i++) text += std::string(argv[i]) + " ";
    } else {
        std::string line;
        while (std::getline(std::cin, line)) text += line + " ";
    }

    std::vector<Subset> subsets;
    std::string error;
    if (!parse(text, subsets, error)) {
        std::cerr << "Ошибка ввода: " << error << "\n";
        return 1;
    }

    int bestA = 0, bestB = 1, bestCount = -1;
    std::vector<std::string> bestCommon;
    for (size_t a = 0; a < subsets.size(); a++) {
        for (size_t b = a + 1; b < subsets.size(); b++) {
            const Subset& small = subsets[a].items.size() <= subsets[b].items.size() ? subsets[a] : subsets[b];
            const Subset& large = &small == &subsets[a] ? subsets[b] : subsets[a];
            std::vector<std::string> common;
            for (const std::string& x : small.items) {
                if (large.set->contains(x)) common.push_back(x);
            }
            if (static_cast<int>(common.size()) >= bestCount) {
                bestCount = static_cast<int>(common.size());
                bestA = static_cast<int>(a);
                bestB = static_cast<int>(b);
                bestCommon = common;
            }
        }
    }

    std::cout << "{" << format(subsets[bestA]) << ", " << format(subsets[bestB])
              << "}, количество общих элементов: " << bestCount;
    if (bestCount > 0) {
        std::cout << " (элементы ";
        for (size_t i = 0; i < bestCommon.size(); i++) std::cout << (i ? ", " : "") << bestCommon[i];
        std::cout << ")";
    }
    std::cout << "\n";
    return 0;
}
