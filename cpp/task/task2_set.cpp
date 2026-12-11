

#include "hashset.h"

#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

using SetCollection = std::map<std::string, std::unique_ptr<HashSet>>;

void loadFromFile(const std::string& path, SetCollection& sets) {
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream in(line);
        std::string kind, name, item;
        if (!(in >> kind >> name) || kind != "SET") continue;
        auto set = std::make_unique<HashSet>();
        while (in >> item) set->add(item);
        sets[name] = std::move(set);
    }
}

bool saveToFile(const std::string& path, SetCollection& sets) {
    std::ofstream file(path);
    if (!file) return false;
    for (auto& [name, set] : sets) {
        file << "SET " << name;
        std::string* items = set->all();
        for (int i = 0; i < set->size(); i++) file << " " << items[i];
        delete[] items;
        file << "\n";
    }
    return true;
}

void usage(const char* program) {
    std::cerr << "Использование: " << program << " --file <файл> --query '<SETADD|SETDEL|SET_AT> [имя] <элемент>'\n";
}

}  

int main(int argc, char* argv[]) {
    std::string filePath, query;
    for (int i = 1; i + 1 < argc; i += 2) {
        std::string key = argv[i];
        if (key == "--file") filePath = argv[i + 1];
        else if (key == "--query") query = argv[i + 1];
    }
    if (filePath.empty() || query.empty()) {
        usage(argv[0]);
        return 1;
    }

    std::istringstream in(query);
    std::vector<std::string> tokens;
    for (std::string t; in >> t;) tokens.push_back(t);
    if (tokens.size() < 2 || tokens.size() > 3) {
        usage(argv[0]);
        return 1;
    }
    const std::string& command = tokens[0];
    std::string name = tokens.size() == 3 ? tokens[1] : "set";
    const std::string& item = tokens.back();

    SetCollection sets;
    loadFromFile(filePath, sets);

    if (command == "SET_AT") {
        auto it = sets.find(name);
        bool present = it != sets.end() && it->second->contains(item);
        std::cout << (present ? "TRUE" : "FALSE") << "\n";
        return 0;
    }

    if (command == "SETADD") {
        auto& set = sets[name];
        if (!set) set = std::make_unique<HashSet>();
        if (set->contains(item)) {
            std::cout << "-> элемент " << item << " уже есть в множестве " << name << "\n";
        } else {
            set->add(item);
            std::cout << "-> добавлен " << item << " в множество " << name << "\n";
        }
    } else if (command == "SETDEL") {
        auto it = sets.find(name);
        if (it == sets.end() || !it->second->contains(item)) {
            std::cout << "-> элемента " << item << " нет в множестве " << name << "\n";
            return 0;
        }
        it->second->remove(item);
        std::cout << "-> удалён " << item << " из множества " << name << "\n";
    } else {
        std::cerr << "Неизвестная команда: " << command << "\n";
        return 1;
    }

    if (!saveToFile(filePath, sets)) {
        std::cerr << "Не удалось записать файл " << filePath << "\n";
        return 1;
    }
    return 0;
}
