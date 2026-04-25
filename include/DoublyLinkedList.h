#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include "Node.h"
#include <iostream>
#include <stdexcept>

template <typename T>
class DoublyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    std::shared_ptr<Node<T>> tail;
    int listSize;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), listSize(0) {}

    ~DoublyLinkedList() {
        while (head) {
            head = head->next;
        }
    }

    void push_front(const T& data) {
        auto newNode = std::make_shared<Node<T>>(data);
        if (!head) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        listSize++;
    }

    void push_back(const T& data) {
        auto newNode = std::make_shared<Node<T>>(data);
        if (!tail) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        listSize++;
    }

    void pop_front() {
        if (!head) throw std::runtime_error("List is empty");
        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev.reset();
        }
        listSize--;
    }

    void pop_back() {
        if (!tail) throw std::runtime_error("List is empty");
        if (head == tail) {
            head = tail = nullptr;
        } else {
            tail = tail->prev.lock();
            tail->next = nullptr;
        }
        listSize--;
    }

    T& get(int index) {
        if (index < 0 || index >= listSize) throw std::out_of_range("Index out of range");
        auto temp = head;
        for (int i = 0; i < index; ++i) {
            temp = temp->next;
        }
        return temp->data;
    }

    void insert(int index, const T& data) {
        if (index < 0 || index > listSize) throw std::out_of_range("Index out of range");
        if (index == 0) {
            push_front(data);
            return;
        }
        if (index == listSize) {
            push_back(data);
            return;
        }
        auto newNode = std::make_shared<Node<T>>(data);
        auto temp = head;
        for (int i = 0; i < index; ++i) {
            temp = temp->next;
        }
        newNode->next = temp;
        newNode->prev = temp->prev;
        temp->prev.lock()->next = newNode;
        temp->prev = newNode;
        listSize++;
    }

    void remove(int index) {
        if (index < 0 || index >= listSize) throw std::out_of_range("Index out of range");
        if (index == 0) {
            pop_front();
            return;
        }
        if (index == listSize - 1) {
            pop_back();
            return;
        }
        auto temp = head;
        for (int i = 0; i < index; ++i) {
            temp = temp->next;
        }
        temp->prev.lock()->next = temp->next;
        temp->next->prev = temp->prev;
        listSize--;
    }

    int size() const { return listSize; }

    bool isEmpty() const { return listSize == 0; }

    int find(const T& data) const {
        auto temp = head;
        int index = 0;
        while (temp) {
            if (temp->data == data) return index;
            temp = temp->next;
            index++;
        }
        return -1;
    }

    void print() const {
        auto temp = head;
        std::cout << "[";
        while (temp) {
            std::cout << temp->data;
            if (temp->next) std::cout << ", ";
            temp = temp->next;
        }
        std::cout << "]" << std::endl;
    }
};

#endif