# Лабораторная работа №2. Алгоритмы и абстрактные структуры данных

Реализация заданий выполнена на двух языках программирования: C++ и Go.
Все задания основаны на структурах данных, реализованных в Лабораторной работе №1.

## Структура проектов

В ходе работы файлы были структурированы для удобства сборки и поддержки:

* `cpp/` - проект на C++.
  * `cpp/` - реализация структур данных (`.cpp`).
  * `headers/` - заголовочные файлы (`.h`).
  * `task/` - исходные коды заданий (от `task1_dfs.cpp` до `task7_lfu.cpp`).
  * `bin/` - папка для скомпилированных исполняемых файлов (игнорируется Git).
* `go/` - проект на Go.
  * `ds/` - пакет с реализацией структур данных.
  * `1.go` ... `7.go` - файлы с решениями заданий.
  * `go.mod` - файл модуля.

---

## Сборка и запуск (C++)

Для сборки используется компилятор `g++`. Флаг `-Iheaders` указывает компилятору, где искать заголовочные файлы.

Выполните команды в терминале (находясь в папке `cpp`):

```bash
# Создать папку для бинарников
mkdir -p bin

# Задание 1
g++ task/task1_dfs.cpp cpp/stack.cpp cpp/list.cpp cpp/hashset.cpp cpp/complete_tree.cpp -Iheaders -o bin/task1

# Задание 2
g++ task/task2_set.cpp cpp/hashset.cpp cpp/list.cpp -Iheaders -o bin/task2

# Задание 3
g++ task/task3_intersection.cpp cpp/hashset.cpp cpp/list.cpp -Iheaders -o bin/task3

# Задание 4
g++ task/task4_pyramid.cpp cpp/array.cpp -Iheaders -o bin/task4

# Задание 5
g++ task/task5_bst_height.cpp cpp/bst.cpp -Iheaders -o bin/task5

# Задание 6
g++ task/task6_hash.cpp cpp/hashset.cpp cpp/list.cpp -Iheaders -o bin/task6

# Задание 7
g++ task/task7_lfu.cpp cpp/lfu_cache.cpp cpp/list.cpp -Iheaders -o bin/task7
