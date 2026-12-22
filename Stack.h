#ifndef STACK_H
#define STACK_H

template <class T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& x) : data(x), next(0) {}
    };
    Node* topNode;
    int count;
public:
    Stack() : topNode(0), count(0) {}
    ~Stack() { while (!empty()) pop(); }
    void push(const T& x) {
        Node* p = new Node(x);
        p->next = topNode;
        topNode = p;
        count++;
    }
    bool pop() {
        if (!topNode) return false;
        Node* p = topNode;
        topNode = topNode->next;
        delete p;
        count--;
        return true;
    }
    T top() const { return topNode ? topNode->data : T(); }
    bool empty() const { return topNode == 0; }
    int size() const { return count; }
};

#endif
