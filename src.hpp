// Only allowed headers
#include <cstdio>
#include <iostream>

template <typename T>
class LinkedList {
protected:
    struct Node {
        T val;
        Node *next;
        Node(const T &v, Node *n = nullptr) : val(v), next(n) {}
    };
    Node *head;
    Node *tail;
    int n;

public:
    // Virtual interface for derived classes; not used in base
    virtual const char *name() { return "LinkedList"; }
    virtual T peak() { return T(); }
    virtual T pop() { return T(); }
    virtual void push(T) {}

    LinkedList() : head(nullptr), tail(nullptr), n(0) {}

    LinkedList(const LinkedList &other) : head(nullptr), tail(nullptr), n(0) {
        Node *cur = other.head;
        while (cur) {
            pushBack(cur->val);
            cur = cur->next;
        }
    }

    ~LinkedList() {
        while (head) {
            Node *tmp = head;
            head = head->next;
            delete tmp;
        }
        tail = nullptr;
        n = 0;
    }

    void pushFront(const T &val) {
        Node *node = new Node(val, head);
        head = node;
        if (!tail) tail = head;
        ++n;
    }

    void pushBack(const T &val) {
        Node *node = new Node(val, nullptr);
        if (!tail) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        ++n;
    }

    T popFront() {
        if (!head) return T();
        Node *node = head;
        T v = node->val;
        head = head->next;
        if (!head) tail = nullptr;
        delete node;
        --n;
        return v;
        
    }

    T popBack() {
        if (!head) return T();
        if (head == tail) {
            T v = head->val;
            delete head;
            head = tail = nullptr;
            --n;
            return v;
        }
        Node *prev = head;
        while (prev->next != tail) prev = prev->next;
        T v = tail->val;
        delete tail;
        tail = prev;
        tail->next = nullptr;
        --n;
        return v;
    }

    int size() const { return n; }

    void print() {
        Node *cur = head;
        while (cur) {
            std::cout << cur->val << ' ';
            cur = cur->next;
        }
        std::cout << '\n';
    }
};

template <typename T>
class Stack : public LinkedList<T> {
public:
    const char *name() override { return "Stack"; }
    T peak() override { return this->tail ? this->tail->val : T(); }
    T pop() override { return this->popBack(); }
    void push(T val) override { this->pushBack(val); }
};

template <typename T>
class Queue : public LinkedList<T> {
public:
    const char *name() override { return "Queue"; }
    T peak() override { return this->head ? this->head->val : T(); }
    T pop() override { return this->popFront(); }
    void push(T val) override { this->pushBack(val); }
};

