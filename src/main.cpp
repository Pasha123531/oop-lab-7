#include <iostream>
#include <string>
#include <windows.h>
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"

int main() {
    SetConsoleOutputCP(65001);
    try {
        std::cout << "--- Однозв'язний список (Singly Linked List) ---" << std::endl;
        SinglyLinkedList<int> sList;
        sList.push_back(10);
        sList.push_back(20);
        sList.push_front(5);
        sList.print();
        
        std::cout << "Розмір: " << sList.size() << std::endl;
        sList.insert(1, 15);
        sList.print(); 
        
        sList.remove(2);
        sList.print(); 
        
        std::cout << "Індекс елемента 15: " << sList.find(15) << std::endl;
        
        sList.pop_front();
        sList.pop_back();
        sList.print(); 

        std::cout << "\n--- Двозв'язний список (Doubly Linked List) для std::string ---" << std::endl;
        DoublyLinkedList<std::string> dList;
        dList.push_back("World");
        dList.push_back("!");
        dList.push_front("Hello");
        dList.print(); 
        
        dList.insert(1, "Beautiful");
        dList.print(); 
        
        dList.remove(3);
        dList.print(); 
        
        std::cout << "Чи порожній: " << (dList.isEmpty() ? "Так" : "Ні") << std::endl;

        std::cout << "\n--- Тест Exceptions ---" << std::endl;

        dList.get(10); 

    } catch (const std::exception& e) {
        std::cerr << "Виняток: " << e.what() << std::endl;
    }

    return 0;
}
