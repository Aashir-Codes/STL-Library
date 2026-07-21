#include <iostream>
#include "Vector.h"
#include <exception>
#include <iomanip>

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
            throw(std::runtime_error("Stack under flow"));

        stack.Pop_back();
    }

    T top()
    {
        if (stack.empty())
        {
            throw(std::runtime_error("Stack under flow"));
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

    friend std::ostream &operator<<(std::ostream &out, Stack &object)
    {
        char fill = -37;

        int maxWidth = 0;
        for (int i = 0; i < object.size(); i++)
        {
            int len = std::to_string(object.stack[i]).length();
            if (len > maxWidth)
                maxWidth = len;
        }

        int boxWidth = maxWidth + 4;

        for (int _ = 0; _ < boxWidth; _++)
            out << fill;
        out << std::endl;

        for (int i = object.size() - 1; i >= 0; i--)
        {
            out << fill
                << " "
                << std::right << std::setw(maxWidth) << object.stack[i]
                << " "
                << fill
                << std::endl;
        }

        for (int _ = 0; _ < boxWidth; _++)
            out << fill;
        out << std::endl;

        return out;
    }
};
