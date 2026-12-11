#include "array.h"

Array::Array() {
    capacity = 4;
    count = 0;
    data = new std::string[capacity];
}

Array::~Array() {
    delete[] data;
}

void Array::push_back(const std::string& x) { 
    if (count == capacity) {
        capacity *= 2;
        std::string* nd = new std::string[capacity];
        for (int i = 0; i < count; i++) nd[i] = data[i];
        delete[] data; data = nd;
    }
    data[count++] = x; 
}

void Array::push_at(int i, const std::string& x) {
    if (i < 0 || i > count) { std::cout << "-> ERROR: index\n"; return; }
    if (count == capacity) {
        capacity *= 2;
        std::string* nd = new std::string[capacity];
        for (int j = 0; j < count; j++) nd[j] = data[j];
        delete[] data; data = nd;
    }
    for (int j = count; j > i; j--) data[j] = data[j - 1];
    data[i] = x; count++;
}

std::string Array::get(int i) {
    if (i < 0 || i >= count) { std::cout << "-> ERROR: index\n"; return ""; }
    return data[i];
}

void Array::del(int i) {
    if (i < 0 || i >= count) { std::cout << "-> ERROR: index\n"; return; }
    for (int j = i; j < count - 1; j++) data[j] = data[j + 1];
    count--;
}

void Array::set(int i, const std::string& x) {
    if (i < 0 || i >= count) { std::cout << "-> ERROR: index\n"; return; }
    data[i] = x;
}

int Array::size() { 
    return count; 
}

void Array::print() {
    for (int i = 0; i < count; i++) {
        std::cout << data[i];
        if (i != count - 1) std::cout << " ";
    }
    std::cout << "\n";
}

std::string* Array::all() { 
    return data; 
}

void Array::setAll(const std::string* v, int n) { 
    delete[] data;
    capacity = (n == 0) ? 4 : n * 2;
    count = n;
    data = new std::string[capacity];
    for (int i = 0; i < n; i++) data[i] = v[i];
}