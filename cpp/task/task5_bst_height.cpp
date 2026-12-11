// Задание 5, вариант 7. Высота бинарного дерева поиска.
// Ввод (stdin): целые числа, последовательность заканчивается нулём.
// Повторяющиеся числа не добавляются, балансировка не выполняется.
//
//   echo "7 3 2 1 9 5 4 6 8 0" | ./task5_bst_height   ->  4
//
// Высота поддерживается при вставке: глубина нового узла сравнивается с текущей
// высотой. Вставка O(h), где h — высота дерева (O(log n) в среднем, O(n) в худшем).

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
