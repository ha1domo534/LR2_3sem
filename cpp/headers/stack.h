#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>

struct Stack {
private:
    struct Node {
        std::string val;
        Node* next;
        Node(const std::string& v) : val(v), next(nullptr) {}
    };
    Node* head;
    int cnt;

public:
    Stack();
    ~Stack();
    void push(const std::string& x);
    void pop();
    void peek();
    int size();
    void print();

    bool empty() const;
    std::string top() const;      
    std::string popValue();      
    std::string* all();
    void setAll(const std::string* v, int n);
};

#endif