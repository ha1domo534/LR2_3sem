#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>

struct Queue {
private:
    struct Node {
        std::string val;
        Node* next;
        Node(const std::string& v) : val(v), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int cnt;

public:
    Queue();
    ~Queue();
    void push(const std::string& x);
    void pop();
    void peek();
    int size();
    void print();

    // Добавлено в ЛР2
    bool empty() const;
    std::string front() const;
    std::string popValue();
    std::string* all();
    void setAll(const std::string* v, int n);
};

#endif