#ifndef QUEUE_H
#define QUEUE_H

template <class T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& x) : data(x), next(0) {}
    };
    Node* first;
    Node* last;
    int count;
public:
    Queue() : first(0), last(0), count(0) {}
    ~Queue() { while (!empty()) pop(); }
    void push(const T& x) {
        Node* p = new Node(x);
        if (!last) first = last = p;
        else { last->next = p; last = p; }
        count++;
    }
    bool pop() {
        if (!first) return false;
        Node* p = first;
        first = first->next;
        if (!first) last = 0;
        delete p;
        count--;
        return true;
    }
    T front() const { return first ? first->data : T(); }
    bool empty() const { return first == 0; }
    int size() const { return count; }
};

#endif
