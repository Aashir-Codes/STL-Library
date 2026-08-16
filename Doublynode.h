#pragma once

template <typename Type>
class DoubleNode
{
private:
    Type value;
    DoubleNode<Type> *next;
    DoubleNode<Type> *previous;

public:
    DoubleNode(Type _value)
    {
        value = _value;
        next = previous = nullptr;
    }

    void assign_next(DoubleNode<Type> *ptr)
    {
        next = ptr;
    }

    void assign_previous(DoubleNode<Type> *ptr)
    {
        previous = ptr;
    }

    DoubleNode<Type> *get_next() const { return next; }
    DoubleNode<Type> *get_prev() const { return previous; }
    Type get_value() const { return value; }
};