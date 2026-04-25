#ifndef NODE_H
#define NODE_H
#include <memory>

template <typename T>
struct Node {
    T data;
    std::shared_ptr<Node<T>> next;
    std::weak_ptr<Node<T>> prev; // Лише у двозв'язному списку для уникнення циклічних посилань

    Node(const T& val) : data(val), next(nullptr) {}
};

#endif // NODE_H