#include <exception>
#include "LinkList.h"
#include <iostream>

using namespace std;

template <typename Type>
class deque
{
private:
    LinkList<Type> Data;

public:
    void push_back(Type value)
    {
        Data.insert_at_back(value); // O(n)
    }

    void push_front(Type value)
    {
        Data.insert_at_front(value);
    }

    void pop_back()
    {

        if (Data.empty())
        {
            throw(std::invalid_argument("Deque is empty!!!"));
        }

        Data.delete_at_back();
    }

    void pop_front()
    {

        if (Data.empty())
        {
            throw(std::invalid_argument("Deque is empty!!!"));
        }
        Data.delete_at_front();
    }

    Type front()
    {
        if (Data.empty())
        {
            throw(std::invalid_argument("Deque is empty!!!"));
        }

        return Data.get_at(1);
    }

    Type back()
    {
        if (Data.empty())
        {
            throw(std::invalid_argument("Deque is empty!!!"));
        }

        return Data.get_at(Data.get_size())
    }
};