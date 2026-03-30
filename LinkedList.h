//
// Created by Christopher Vaughn on 10/24/25.
//

#ifndef CIRCULARTEMPLATEDLIST_LINKEDLIST_H
#define CIRCULARTEMPLATEDLIST_LINKEDLIST_H

#include "Media.h"
#include <iostream>

template <typename T>
struct Node {
    T data;
    Node<T>* next;
    Node(T data) : data(data), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    Node<T>* current;   // Current Play Item

public:
    LinkedList() : head(nullptr), tail(nullptr), current(nullptr) {}

    ~LinkedList() {
        if (head == nullptr) return;
        Node<T>* current_node = head;
        Node<T>* next_node = nullptr;
        do {
            next_node = current_node->next;
            delete current_node->data;  //    Delete  (Media*)
            delete current_node;
            current_node = next_node;
        } while (current_node != head);
        head = tail = current = nullptr;
        std::cout << "\n[Playlist cleanup complete. All memory deallocated.]" << std::endl;
    }

    void insert(T newData) {
        Node<T>* newNode = new Node<T>(newData);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
            tail->next = head;
            current = head;
        } else {
            tail->next = newNode;
            tail = newNode;
            tail->next = head;
        }
    }

    void displayList() const {
        if (head == nullptr) {
            std::cout << "\n[Playlist is empty.]" << std::endl;
            return;
        }
        std::cout << "\n--- Current Playlist ---" << std::endl;
        Node<T>* current_node = head;
        int index = 1;
        do {
            std::cout << index++ << ". " << current_node->data->toString() << std::endl;
            current_node = current_node->next;
        } while (current_node != head);
        std::cout << "------------------------" << std::endl;
    }

    void playCurrent() const {
        if (head != nullptr) {
            head->data->play();
        } else {
            std::cout << "[Playlist is empty. Nothing to play.]" << std::endl;
        }
    }

    void playNext() {
        if (head == nullptr) {
            std::cout << "[Playlist is empty. Nothing to play.]" << std::endl;
            return;
        }
        current = current->next;
        current->data->play();
    }
};

#endif //CIRCULARTEMPLATEDLIST_LINKEDLIST_H