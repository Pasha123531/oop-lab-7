#ifndef SINGLYLINKEDLIST_H
#define SINGLYLINKEDLIST_H

#include "Node.h"
#include <iostream>
#include <stdexcept>

template <typename T>
class SinglyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    int listSize;

public:
    SinglyLinkedList() : head(nullptr), listSize(0) {}

    ~SinglyLinkedList() {
        while (head) {
            head = head->next;
        }
    }

    void push_front(const T& data) {
        auto newNode = std::make_shared<Node<T>>(data);
        newNode->next = head;
        head = newNode;
        listSize++;
    }

    void push_back(const T& data) {
        auto newNode = std::make_shared<Node<T>>(data);
        if (!head) {
            head = newNode;
        } else {
            auto temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        listSize++;
    }

    void pop_front() {
        if (!head) throw std::runtime_error("List is empty");
        head = head->next;
        listSize--;
    }

    void pop_back() {
        if (!head) throw std::runtime_error("List is empty");
        if (!head->next) {
            head = nullptr;
        } else {
            auto temp = head;
            while (temp->next->next) {
                temp = temp->next;
            }
            temp->next = nullptr;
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
        auto newNode = std::make_shared<Node<T>>(data);
        auto temp = head;
        for (int i = 0; i < index - 1; ++i) {
            temp = temp->next;
        }
        newNode->next = temp->next;
        temp->next = newNode;
        listSize++;
    }

    void remove(int index) {
        if (index < 0 || index >= listSize) throw std::out_of_range("Index out of range");
        if (index == 0) {
            pop_front();
            return;
        }
        auto temp = head;
        for (int i = 0; i < index - 1; ++i) {
            temp = temp->next;
        }
        temp->next = temp->next->next;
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
        return -1; // -1, елемент не знайдено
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