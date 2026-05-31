#pragma once
#include <iostream>
#include <stdexcept> //exceptions like out_of_range
#include <utility>   //gives std::move, std::swap

template <typename T>
class DynamicArray {
private:
    T* data;           //pointer to array in heap
    int m_size;       //number of elements currently used
    int m_capacity;   //total allocated space

    void resize(int newCapacity) {     //Increase array size when full
        if (newCapacity < 1) newCapacity = 1;
        T* newData = new T[newCapacity];      //allocates new memory
        for (int i = 0; i < m_size; ++i) newData[i] = std::move(data[i]);  //Move all old elements into new array
        delete[] data;     //delete old box
        data = newData;
        m_capacity = newCapacity;
    }
    void quickSort(int left, int right) {    //Sort items inside array
        if (left >= right) return;
        T pivot = data[(left + right) / 2];     //pick middle value
        int i = left, j = right;
        while (i <= j) {
            while (data[i] < pivot) ++i;   //Skip all values smaller than pivot
            while (pivot < data[j]) --j;  //Skip all values bigger than pivot
            if (i <= j) { std::swap(data[i], data[j]); ++i; --j; }  //swap incorrect ones
        }
        if (left < j) quickSort(left, j);
        if (i < right) quickSort(i, right);
    }
public:
    DynamicArray() : data(new T[10]), m_size(0), m_capacity(10) {}  //Default constructor
    explicit DynamicArray(int cap) : data(new T[cap > 0 ? cap : 1]),m_size(0), m_capacity(cap > 0 ? cap : 1) {}
    ~DynamicArray() { delete[] data; }
    //COPY CONSTRUCTOR
    DynamicArray(const DynamicArray& other) : data(new T[other.m_capacity]), m_size(other.m_size), m_capacity(other.m_capacity) { for (int i=0;i<m_size;++i) data[i]=other.data[i]; }
    DynamicArray(DynamicArray&& other) noexcept : data(other.data), m_size(other.m_size), m_capacity(other.m_capacity) { other.data=nullptr; other.m_size=0; other.m_capacity=0; }
    DynamicArray& operator=(const DynamicArray& other) { if (this!=&other){ delete[] data; m_size=other.m_size; m_capacity=other.m_capacity; data=new T[m_capacity]; for(int i=0;i<m_size;++i)data[i]=other.data[i]; } return *this; }
    DynamicArray& operator=(DynamicArray&& other) noexcept { if (this!=&other){ delete[] data; data=other.data; m_size=other.m_size; m_capacity=other.m_capacity; other.data=nullptr; other.m_size=0; other.m_capacity=0; } return *this; }

    void append(const T& value) { if (m_size >= m_capacity) resize(m_capacity * 2); data[m_size++] = value; }
    void insert(int index, const T& value) { if (index < 0 || index > m_size) throw std::out_of_range("DynamicArray: index out of range"); if (m_size >= m_capacity) resize(m_capacity * 2); for(int i=m_size;i>index;--i) data[i]=data[i-1]; data[index]=value; ++m_size; }
    void remove(int index) { if (index < 0 || index >= m_size) throw std::out_of_range("DynamicArray: index out of range"); for (int i=index;i<m_size-1;++i) data[i]=data[i+1]; --m_size; }
    T& get(int index) { if (index < 0 || index >= m_size) throw std::out_of_range("DynamicArray: index out of range"); return data[index]; }
    const T& get(int index) const { if (index < 0 || index >= m_size) throw std::out_of_range("DynamicArray: index out of range"); return data[index]; }
    void set(int index, const T& value) { get(index) = value; }
    int size() const { return m_size; }
    int capacity() const { return m_capacity; }
    bool isEmpty() const { return m_size == 0; }
    void clear() { m_size = 0; }
    bool contains(const T& value) const { for(int i=0;i<m_size;++i) if(data[i]==value) return true; return false; }
    void sort() { if (m_size > 1) quickSort(0, m_size - 1); }
    T* begin() { return data; } T* end() { return data + m_size; }
    const T* begin() const { return data; } const T* end() const { return data + m_size; }
    T& operator[](int index) { return get(index); }
    const T& operator[](int index) const { return get(index); }
    bool operator==(const DynamicArray& other) const { if (m_size != other.m_size) return false; for(int i=0;i<m_size;++i) if(!(data[i]==other.data[i])) return false; return true; }
    friend std::ostream& operator<<(std::ostream& os, const DynamicArray& arr) { os << "["; for(int i=0;i<arr.m_size;++i){ os << arr.data[i]; if(i+1<arr.m_size) os << ", "; } return os << "]"; }
};
