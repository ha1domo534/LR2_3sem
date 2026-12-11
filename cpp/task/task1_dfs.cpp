
#include "complete_tree.h"
#include "hash_tables.h"
#include "hashset.h"
#include "list.h"
#include "stack.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

std::vector<std::string> dfsTree(CompleteBinaryTree& tree) {
    std::vector<std::string> order;
    int n = tree.size();
    if (n == 0) return order;
    std::string* values = tree.all();

    Stack stack;
    stack.push("0");
    while (!stack.empty()) {
        int i = std::stoi(stack.popValue());
        order.push_back(values[i]);
        int right = 2 * i + 2;
        int left = 2 * i + 1;
        if (right < n) stack.push(std::to_string(right));
        if (left < n) stack.push(std::to_string(left));
    }
    delete[] values;
    return order;
}

class Graph {
public:
    ~Graph() {
        for (const std::string& v : vertices_) delete *adjacency_.get(v);
    }

    void addEdge(const std::string& from, const std::string& to, bool directed) {
        neighbours(from)->push_back(to);
        neighbours(to);
        if (!directed) neighbours(to)->push_back(from);
    }

    bool hasVertex(const std::string& v) { return adjacency_.contains(v); }

    std::vector<std::string> dfs(const std::string& start) {
        std::vector<std::string> order;
        HashSet visited;
        Stack stack;
        stack.push(start);
        while (!stack.empty()) {
            std::string v = stack.popValue();
            if (visited.contains(v)) continue;
            visited.add(v);
            order.push_back(v);
            std::vector<std::string> next = (*adjacency_.get(v))->all();
            for (auto it = next.rbegin(); it != next.rend(); ++it) {
                if (!visited.contains(*it)) stack.push(*it);
            }
        }
        return order;
    }

private:
    SinglyList* neighbours(const std::string& v) {
        if (SinglyList** list = adjacency_.get(v)) return *list;
        auto* list = new SinglyList();
        adjacency_.put(v, list);
        vertices_.push_back(v);
        return list;
    }

    ChainHashTable<std::string, SinglyList*> adjacency_;
    std::vector<std::string> vertices_;
};

void printOrder(const std::string& title, const std::vector<std::string>& order) {
    std::cout << title;
    for (size_t i = 0; i < order.size(); i++) std::cout << (i ? " -> " : "") << order[i];
    std::cout << "\n";
}

int runTree(const std::vector<std::string>& values) {
    CompleteBinaryTree tree;
    for (const std::string& v : values) tree.insert(v);
    std::cout << "Дерево (по уровням):";
    for (const std::string& v : values) std::cout << " " << v;
    std::cout << "\n";
    printOrder("DFS (прямой обход): ", dfsTree(tree));
    return 0;
}

int runGraph(const std::string& start, const std::vector<std::string>& edges) {
    Graph graph;
    for (const std::string& e : edges) {
        size_t pos = e.find_first_of("->");
        if (pos == std::string::npos || pos == 0 || pos + 1 >= e.size()) {
            std::cerr << "Неверное ребро: " << e << " (ожидается X-Y или X>Y)\n";
            return 1;
        }
        graph.addEdge(e.substr(0, pos), e.substr(pos + 1), e[pos] == '>');
    }
    if (!graph.hasVertex(start)) {
        std::cerr << "Вершины " << start << " нет в графе\n";
        return 1;
    }
    std::cout << "Рёбра:";
    for (const std::string& e : edges) std::cout << " " << e;
    std::cout << "\n";
    printOrder("DFS из " + start + ": ", graph.dfs(start));
    return 0;
}

}  

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);
    if (args.empty()) {
        runTree({"1", "2", "3", "4", "5", "6", "7"});
        std::cout << "\n";
        return runGraph("A", {"A-B", "A-C", "B-D", "C-D", "D-E", "F-G"});
    }
    if (args[0] == "tree" && args.size() >= 2) {
        return runTree({args.begin() + 1, args.end()});
    }
    if (args[0] == "graph" && args.size() >= 3) {
        return runGraph(args[1], {args.begin() + 2, args.end()});
    }
    std::cerr << "Использование:\n  " << argv[0] << " tree <значения по уровням>\n  " << argv[0]
              << " graph <старт> <рёбра X-Y или X>Y>\n";
    return 1;
}
