#pragma once

#include <iostream>
#include <exception>
#include "Vector.h"
#include <stdexcept>

template <typename Type>

class queue
{

private:
    Vector<Type> values;

public:
    queue()
    {
    }

    queue(int size)
    {
        if (size < 0)
        {
            throw(std::invalid_argument("Invalid queue size!!!"));
        }
        values.reserve(size);
    }

    void push(Type value)
    {
        values.push_back(value);
    }

    void pop()
    {
        if (values.empty())
        {
            throw(std::invalid_argument("Queue is Empty!!!"));
        }

        values.erase(0);
    }

    Type front() const
    {
        if (values.empty())
        {
            throw(std::invalid_argument("Queue is Empty!!!"));
        }
        return values[0];
    }
    Type back() const
    {
        if (values.empty())
        {
            throw(std::invalid_argument("Queue is Empty!!!"));
        }
        return values[values.size() - 1];
    }

    size_t size() const
    {
        return values.size();
    }

    ~queue()
    {
    }

    bool empty() const
    {
        return values.empty();
    }

    friend std::ostream &operator<<(std::ostream &out, const queue<Type> &object)
    {
        if (object.empty())
        {
            out << "[ empty queue ]";
            return out;
        }

        out << "front -> [ ";
        for (size_t i = 0; i < object.size(); i++)
        {
            out << object.values[i];
            if (i < object.size() - 1)
                out << " | ";
        }
        out << " ] <- back";

        return out;
    }
};