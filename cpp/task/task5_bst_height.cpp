#include "bst.h"

#include <iostream>
#include <string>

int main() {
    BinarySearchTree tree;
    std::string token;
    bool terminated = false;
    while (std::cin >> token) {
        long long x = 0;
        try {
            size_t used = 0;
            x = std::stoll(token, &used);
            if (used != token.size()) throw std::invalid_argument(token);
        } catch (const std::exception&) {
            std::cerr << "Ошибка: «" << token << "» не является целым числом\n";
            return 1;
        }
        if (x == 0) {
            terminated = true;
            break;
        }
        tree.insert(x);
    }
    if (!terminated) {
        std::cerr << "Предупреждение: последовательность не завершена нулём\n";
    }
    std::cout << tree.height() << "\n";
    return 0;
}
