#pragma once
#include <exception>
#include <stdexcept>
#include <iostream>

//------------------------------------------------------------

//                     Vector Class

//------------------------------------------------------------

template <typename T>

class Vector
{
private:
  T *arr;
  int size;
  int capacity;

  //------------------------------------------------------------

  //                 Private Functions

  //------------------------------------------------------------
  void Shifting(int index)
  {

    if (index < 0 || index > size - 1)
    {

      throw std::out_of_range("index is out of bound");
    }
    for (int i = index; i < size - 1; i++)
      arr[i] = arr[i + 1];
  }

public:
  //------------------------------------------------------------

  //                     Iterator Class

  //------------------------------------------------------------
  class Iterator
  {

  private:
    T *ptr;

  public:
    Iterator(T *_ptr)
        : ptr(_ptr) {};

    Iterator &operator++()
    {
      ++ptr;
      return *this;
    }

    Iterator operator++(int)
    {

      Iterator temp = *this;
      ++ptr;
      return temp;
    }

    Iterator &operator--()
    {
      --ptr;
      return *this;
    }

    Iterator operator--(int)
    {

      Iterator temp = *this;
      --ptr;
      return temp;
    }

    T &operator*() { return *ptr; }
    T *operator->() { return ptr; }

    bool operator!=(const Iterator &other) const { return ptr != other.ptr; }
    bool operator==(const Iterator &other) const { return ptr == other.ptr; }
  };

  //------------------------------------------------------------

  //                     REVERSE ITERATOR

  //------------------------------------------------------------
  class ReverseIterator
  {

  private:
    T *ptr;

  public:
    ReverseIterator(T *_ptr)
        : ptr(_ptr) {};

    ReverseIterator &operator++()
    {
      --ptr;
      return *this;
    }

    ReverseIterator operator++(int)
    {

      ReverseIterator temp = *this;
      --ptr;
      return temp;
    }

    ReverseIterator &operator--()
    {
      ++ptr;
      return *this;
    }

    ReverseIterator operator--(int)
    {

      ReverseIterator temp = *this;
      ++ptr;
      return temp;
    }

    T &operator*() { return *ptr; }
    T *operator->() { return ptr; }

    bool operator!=(const ReverseIterator &other) const { return ptr != other.ptr; }
    bool operator==(const ReverseIterator &other) const { return ptr == other.ptr; }
  };

  //------------------------------------------------------------

  //                  RULE OF THREE

  //------------------------------------------------------------
  Vector() : size(0), capacity(1), arr(new T[capacity]{}) {};

  Vector(int _size, int value)
  {
    if (_size < 0)
      throw std::invalid_argument("You cannot initialise a vector with negative size");

    capacity = _size;
    size = 0;
    arr = new T[capacity]{};

    for (int i = 0; i < _size; i++)
    {
      arr[size++] = value;
    }
  }
  Vector(int _size)
  {
    if (_size < 0)
      throw std::invalid_argument(
          "You cannot initialise a vector with negative size");
    capacity = _size;
    size = 0;
    arr = new T[capacity]{};
  }

  Vector(const Vector &other)
  {
    size = other.size;
    capacity = other.capacity;

    arr = new T[capacity]{};
    for (int i = 0; i < other.size; i++)
      arr[i] = other.arr[i];
  }

  Vector &operator=(const Vector &other)
  {
    if (this == &other)
      return *this;
    size = other.size;
    capacity = other.capacity;
    delete[] arr;
    arr = new T[capacity]{};
    for (int i = 0; i < other.size; i++)
      arr[i] = other.arr[i];

    return *this;
  }

  ~Vector() { delete[] arr; }

  //------------------------------------------------------------

  //                 CAPACITY MANAGEMENT

  //------------------------------------------------------------

  T &operator[](int index)
  {
    if (index < 0 || index >= size)
      throw(std::out_of_range("Index is out of Bound!"));

    return arr[index];
  }

  const T &operator[](int index) const
  {
    if (index < 0 || index >= size)
      throw std::out_of_range("Index is out of Bound!");
    return arr[index];
  }

  void Pop_back()
  {
    if (size == 0)
      throw std::underflow_error("Cannot pop from empty vector");
    size--;
  }
  void push_back(T object)
  {
    if (size == capacity)
      reserve((capacity == 0) ? 1 : capacity * 2);

    arr[size++] = object;
  }

  void resize(int n)
  {
    if (n > capacity)
      reserve(n);

    size = n;
  }

  void reserve(int n)
  {
    if (n <= capacity)
      return;

    T *newArr = new T[n]{};
    for (int i = 0; i < size; i++)
      newArr[i] = arr[i];

    delete[] arr;
    arr = newArr;
    capacity = n;
  }
  void clear()
  {
    size = 0;
    // just reset the marker, keep the allocation, so this function doesn't depend on other ok
  }

  T front()
  {
    if (size == 0)
      throw(std::invalid_argument("You vector is empty right now"));

    return arr[0];
  }

  T back()
  {
    if (size == 0)
      throw(std::invalid_argument("You vector is empty right now"));

    return arr[size - 1];
  }

  void insert(int index, T value)
  {
    if (index < 0 || index > size - 1)
    {

      throw std::out_of_range("index is out of bound");
    }

    if (size == capacity)
      reserve((capacity == 0) ? 1 : capacity * 2);

    for (int i = size; i > index; i--)
      std::swap(arr[i], arr[i - 1]);

    arr[index] = value;

    size++;
  }

  void erase(int index)
  {
    if (index < 0 || index > size - 1)
    {

      throw std::out_of_range("index is out of bound");
    }

    Shifting(index);

    size--;
  }

  bool contains(T value)
  {
    for (auto &element : *this)
    {
      if (element == value)
        return true;
      ;
    }

    return false;
  }
  int get_size() const { return size; }
  int get_capacity() const { return capacity; }
  bool empty() const { return size == 0; }

  //------------------------------------------------------------

  //                   ITERATOR SUPPORT

  //------------------------------------------------------------
  Iterator begin() { return Iterator(arr); }
  Iterator end() { return Iterator(arr + size); } // one past the last valid element
  ReverseIterator rbegin() { return ReverseIterator(arr + size - 1); }
  ReverseIterator rend() { return ReverseIterator(arr - 1); }
  const T *cbegin() const { return arr; }
  const T *cend() const { return arr + size; }

  bool operator==(Vector &other)
  {

    if (other.size != size)
      return false;

    for (int i = 0; i < size; i++)
      if (arr[i] != other.arr[i])
        return false;

    return true;
  }

  void Swap(Vector &other)
  {
    T *tempArr = arr;
    int tempSize = size;
    int tempCap = capacity;

    arr = other.arr;
    size = other.size;
    capacity = other.capacity;

    other.arr = tempArr;
    other.size = tempSize;
    other.capacity = tempCap;
  }

  void print()
  {

    std::cout << "Size : " << size << std::endl;
    std::cout << "Capacity: " << capacity << std::endl;
    std::cout << "Data: [ ";

    for (auto &element : *this)
    {
      std::cout << element << " ";
    }

    std::cout << "]" << std::endl;
  }
};
