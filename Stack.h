#include <iostream>
#include "Vector.h"
#include <exception>
template <typename T>
class Stack
{
private:
    Vector<T> stack;

public:
    Stack(int size = 0)
    {
        stack.reserve(size);
    }

    void push(T val)
    {
        stack.push_back(val);
    }

    void pop()
    {
        if (stack.empty())
            throw (std::exception("Stack under flow"))
                stack.Pop_back();
    }

    T top()
    {
        if (stack.empty())
        {
            throw(std::exception("Stack under flow"));
        }

        return stack.back();
    }

    bool is_empty()
    {
        return stack.empty();
    }

    int size() const { return stack.get_size(); }

    bool is_full()
    {
        return stack.get_size() == stack.get_capacity();
    }

    void flush()
    {
        stack.clear();
    }

    friend ofstream &operator<<(ofstream &out, Stack &object)
    {
        char fill = -37;

        for (int _ = 0; _ < 4; _++)
            std::out << fill;

        std::out << endl;

        for (int i = 0; i < object.size(); i++)
        {
            std::out << fill << " " << object.stack[i] << " " << fill << std::endl;
        }

        for (int _ = 0; _ < 4; _++)
            std::out << fill;

        std::out << endl;
    }
};
