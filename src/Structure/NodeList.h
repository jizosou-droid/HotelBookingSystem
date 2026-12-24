#ifndef NODELIST_H
#define NODELIST_H

template <class T>
class NodeList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(0) {}
    };
    Node* head;
    Node* tail;
    int count;

public:
    NodeList() : head(0), tail(0), count(0) {}
    ~NodeList() { clear(); }

    void add(const T& value) {
        Node* p = new Node(value);
        if (!head) head = tail = p;
        else { tail->next = p; tail = p; }
        count++;
    }

    T get(int index) const {
        Node* p = head;
        int i = 0;
        while (p && i < index) { p = p->next; i++; }
        return p ? p->data : T();
    }

    int size() const { return count; }

    void removeAt(int index) {
        if (index < 0 || index >= count) return;
        Node* p = head;
        Node* before = 0;
        for (int i = 0; i < index; i++) { before = p; p = p->next; }
        if (before) before->next = p->next;
        else head = p->next;
        if (p == tail) tail = before;
        delete p;
        count--;
    }

    void clear() {
        while (head) {
            Node* p = head;
            head = head->next;
            delete p;
        }
        tail = 0;
        count = 0;
    }
};

#endif
