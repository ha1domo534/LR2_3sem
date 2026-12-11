#include "stack.h"

Stack::Stack() : head(nullptr), cnt(0) {}

Stack::~Stack() {
    while (head) { Node* t = head; head = head->next; delete t; }
}

void Stack::push(const std::string& x) {
    Node* n = new Node(x); 
    n->next = head; 
    head = n; 
    cnt++;
}

void Stack::pop() {
    if (!head) { std::cout << "-> ERROR: empty\n"; return; }
    std::cout << head->val << "\n";
    Node* t = head; 
    head = head->next; 
    delete t; 
    cnt--;
}

void Stack::peek() {
    if (!head) { std::cout << "-> ERROR: empty\n"; return; }
    std::cout << "-> " << head->val << "\n";
}

int Stack::size() { 
    return cnt; 
}

void Stack::print() {
    Node* p = head;
    while (p) { 
        std::cout << p->val << "\n"; 
        p = p->next; 
    }
}

std::string* Stack::all() {
    std::string* arr = new std::string[cnt];
    Node* p = head;
    for (int i = 0; i < cnt; i++) { 
        arr[i] = p->val; 
        p = p->next; 
    }
    return arr;
}

void Stack::setAll(const std::string* v, int n) {
    while (head) { 
        Node* t = head; 
        head = head->next; 
        delete t; 
    }
    cnt = 0;
    for (int i = n - 1; i >= 0; i--) {
        push(v[i]);
    }
}

bool Stack::empty() const {
    return head == nullptr;
}

std::string Stack::top() const {
    return head ? head->val : std::string();
}

std::string Stack::popValue() {
    if (!head) return std::string();
    std::string v = head->val;
    Node* t = head;
    head = head->next;
    delete t;
    cnt--;
    return v;
}
