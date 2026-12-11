#include "queue.h"

Queue::Queue() : head(nullptr), tail(nullptr), cnt(0) {}

Queue::~Queue() {
    while (head) { Node* t = head; head = head->next; delete t; }
}

void Queue::push(const std::string& x) {
    Node* n = new Node(x);
    if (!head) { head = n; tail = n; }
    else { tail->next = n; tail = n; }
    cnt++;
}

void Queue::pop() {
    if (!head) { std::cout << "-> ERROR: empty\n"; return; }
    std::cout << head->val << "\n";
    Node* t = head; head = head->next; 
    if (!head) tail = nullptr;
    delete t; cnt--;
}

void Queue::peek() {
    if (!head) { std::cout << "-> ERROR: empty\n"; return; }
    std::cout << "-> " << head->val << "\n";
}

int Queue::size() { return cnt; }

void Queue::print() {
    Node* p = head;
    while (p) { std::cout << p->val; if (p->next) std::cout << " "; p = p->next; }
    std::cout << "\n";
}

std::string* Queue::all() {
    std::string* arr = new std::string[cnt];
    Node* p = head;
    for (int i = 0; i < cnt; i++) { arr[i] = p->val; p = p->next; }
    return arr;
}

void Queue::setAll(const std::string* v, int n) {
    while (head) { Node* t = head; head = head->next; delete t; }
    tail = nullptr; cnt = 0;
    for (int i = 0; i < n; i++) push(v[i]);
}

bool Queue::empty() const {
    return head == nullptr;
}

std::string Queue::front() const {
    return head ? head->val : std::string();
}

std::string Queue::popValue() {
    if (!head) return std::string();
    std::string v = head->val;
    Node* t = head;
    head = head->next;
    if (!head) tail = nullptr;
    delete t;
    cnt--;
    return v;
}
