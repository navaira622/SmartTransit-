#pragma once

#include <iostream>
#include <stdexcept>

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;

        Node(const T& value)
            : data(value), next(nullptr) {}
    };

    Node* head;
    int m_size;

public:
    // Constructor
    LinkedList() : head(nullptr), m_size(0) {}

    // Destructor
    ~LinkedList() {
        clear();
    }

    // Copy constructor
    LinkedList(const LinkedList& other)
        : head(nullptr), m_size(0) {
        Node* temp = other.head;
        while (temp) {
            push_back(temp->data);
            temp = temp->next;
        }
    }

    // Assignment operator
    LinkedList& operator=(const LinkedList& other) {
        if (this == &other)
            return *this;

        clear();

        Node* temp = other.head;
        while (temp) {
            push_back(temp->data);
            temp = temp->next;
        }

        return *this;
    }
    // CORE FUNCTIONS

    void push_back(const T& value) {
        Node* newNode = new Node(value);

        if (!head) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = newNode;
        }

        m_size++;
    }

    void push_front(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        m_size++;
    }

    // IMPORTANT: compatibility alias (fixes your append errors)
    void append(const T& value) {
        push_back(value);
    }

    void remove(int index) {
        if (index < 0 || index >= m_size) {
            throw std::out_of_range("LinkedList: index out of range");
        }

        Node* temp = head;

        if (index == 0) {
            head = head->next;
            delete temp;
        } else {
            for (int i = 0; i < index - 1; i++) {
                temp = temp->next;
            }

            Node* del = temp->next;
            temp->next = del->next;
            delete del;
        }

        m_size--;
    }

    T& get(int index) {
        if (index < 0 || index >= m_size) {
            throw std::out_of_range("LinkedList: index out of range");
        }

        Node* temp = head;
        for (int i = 0; i < index; i++) {
            temp = temp->next;
        }

        return temp->data;
    }

    const T& get(int index) const {
        if (index < 0 || index >= m_size) {
            throw std::out_of_range("LinkedList: index out of range");
        }

        Node* temp = head;
        for (int i = 0; i < index; i++) {
            temp = temp->next;
        }

        return temp->data;
    }

    int size() const {
        return m_size;
    }

    bool isEmpty() const {
        return m_size == 0;
    }

    void clear() {
        Node* temp = head;

        while (temp) {
            Node* next = temp->next;
            delete temp;
            temp = next;
        }

        head = nullptr;
        m_size = 0;
    }

    int find(const T& value) const {
        Node* temp = head;
        int index = 0;

        while (temp) {
            if (temp->data == value)
                return index;

            temp = temp->next;
            index++;
        }

        return -1;
    }

    T& operator[](int index) {
        return get(index);
    }

    const T& operator[](int index) const {
        return get(index);
    }

    LinkedList operator+(const LinkedList& other) const {
        LinkedList result(*this);
        Node* temp = other.head;
        while (temp) { result.push_back(temp->data); temp = temp->next; }
        return result;
    }

    class Iterator {
        Node* current;
    public:
        explicit Iterator(Node* n) : current(n) {}
        T& operator*() { return current->data; }
        Iterator& operator++() { current = current->next; return *this; }
        bool operator!=(const Iterator& other) const { return current != other.current; }
    };
    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }

    bool operator==(const LinkedList& other) const {
        if (m_size != other.m_size)
            return false;

        Node* a = head;
        Node* b = other.head;

        while (a && b) {
            if (!(a->data == b->data))
                return false;

            a = a->next;
            b = b->next;
        }

        return true;
    }

    friend std::ostream& operator<<(std::ostream& os, const LinkedList& list) {
        Node* temp = list.head;

        os << "[";
        while (temp) {
            os << temp->data;
            if (temp->next)
                os << " -> ";
            temp = temp->next;
        }
        os << "]";

        return os;
    }
};