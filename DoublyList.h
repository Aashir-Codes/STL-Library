#pragma once
#include "Doublynode.h"
#include <iostream>

template <typename Type>
class DoublyList
{
private:
    DoubleNode<Type> *Head;
    DoubleNode<Type> *Tail;
    int size;

public:
    // -------------------------------------------------------------------------------------------------
    //                                          CONSTRUCTORS
    // -------------------------------------------------------------------------------------------------
    DoublyList(Type _value)
    {
        size = 0;
        Head = Tail = new DoubleNode<Type>(_value);
        size++;
    }

    DoublyList()
    {
        Head = Tail = nullptr;
        size = 0;
    }

    void push_front(Type _value) // This will take constant time
    {
        DoubleNode<Type> *newnode = new DoubleNode<Type>(_value);
        if (Head == nullptr)
        {
            Head = Tail = newnode;
            size++;
            return;
        }

        /*
        what we want is to head to point to newnode
        the previous head node's previous pointer to point to new Head
        ok first save previous Head
        then Head points to newnode
        then previous head previous pointer will point to new Head
        then new Head's next pointer will point to previous Head
        */

        DoubleNode<Type> *previousHead = Head;
        Head = newnode;
        previousHead->assign_previous(Head);
        Head->assign_next(previousHead);
        size++;
    }

    void push_back(Type _value)
    {
        DoubleNode<Type> *newnode = new DoubleNode<Type>(_value);
        if (Head == nullptr)
        {
            Head = Tail = newnode;
            size++;
            return;
        }

        DoubleNode<Type> *previousTail = Tail;
        Tail = newnode;
        newnode->assign_previous(previousTail);
        previousTail->assign_next(newnode);
        size++;
    }

    void insert_at(int position, Type value)
    {
        if (position == 0)
        {
            push_front(value);
            return;
        }

        DoubleNode<Type> *previous = Head;
        for (int i = 0; i < position - 1 && previous != nullptr; i++)
        {
            previous = previous->get_next();
        }

        if (previous == nullptr || previous->get_next() == nullptr)
        {
            push_back(value);
            return;
        }

        DoubleNode<Type> *newnode = new DoubleNode<Type>(value);
        DoubleNode<Type> *next = previous->get_next();
        newnode->assign_next(next);
        newnode->assign_previous(previous);
        next->assign_previous(newnode);
        previous->assign_next(newnode);
        size++;
    }

    //<--------------------------------------------------------------------------->
    //                               UTILITIES
    //<--------------------------------------------------------------------------->

    bool empty() const { return size == 0; }

    DoubleNode<Type> *get_Head() const { return Head; }

    DoubleNode<Type> *get_Tail() const { return Tail; }

    int get_size() const { return size; }

    friend std::ostream &operator<<(std::ostream &out, const DoublyList &List)
    {
        DoubleNode<Type> *current = List.get_Head();

        out << "[ ";

        while (current != nullptr)
        {
            out << current->get_value() << " <=> ";
            current = current->get_next();
        }

        out << "] \n";

        return out;
    }

    // -------------------------------------------------------------------------------------------------
    //                                             DELETE
    // -------------------------------------------------------------------------------------------------

    DoubleNode<Type> *search(Type value)
    {
        if (Head == nullptr)
        {
            throw(std::underflow_error("LinkList is Empty!"));
        }

        DoubleNode<Type> *current = Head; // was List.get_Head() — List doesn't exist here
        while (current != nullptr)
        {
            if (current->get_value() == value)
            {
                return current;
            }
            current = current->get_next();
        }

        throw(std::invalid_argument("Node Not Found!"));
    }

    void pop_front()
    {
        if (Head == nullptr)
        {
            throw(std::underflow_error("LinkList is Empty!"));
        }

        DoubleNode<Type> *newHead = Head->get_next();

        delete Head;

        Head = newHead;

        if (Head != nullptr)
            Head->assign_previous(nullptr);
        else
            Tail = nullptr; // list is now empty, keep Tail in sync

        size--;
    }

    void pop_back()
    {
        if (Head == nullptr)
        {
            throw(std::underflow_error("LinkList is Empty!"));
        }

        DoubleNode<Type> *newTail = Tail->get_prev();

        delete Tail;

        Tail = newTail;

        if (Tail != nullptr)
            Tail->assign_next(nullptr);
        else
            Head = nullptr; // list is now empty, keep Head in sync

        size--;
    }

    void deleteNode(DoubleNode<Type> *ptr)
    {
        if (ptr == Head)
        {
            pop_front();
            return;
        }
        if (ptr == Tail)
        {
            pop_back();
            return;
        }

        bool flag = false;
        DoubleNode<Type> *current = Head; // was List.get_Head() — List doesn't exist here
        while (current != nullptr)
        {
            if (current == ptr)
            {
                flag = true;
                break;
            }
            current = current->get_next();
        }

        if (!flag)
        {
            throw(std::invalid_argument("Node Not Found!"));
        }

        ptr->get_prev()->assign_next(ptr->get_next());
        ptr->get_next()->assign_previous(ptr->get_prev());
        delete ptr; // free the memory
        size--;     // keep size accurate
    }

    ~DoublyList()
    {
        DoubleNode<Type> *current = Head;
        while (current != nullptr)
        {
            DoubleNode<Type> *next = current->get_next(); // save next before deleting
            delete current;                               // free current node
            current = next;                               // move forward
        }

        Head = Tail = nullptr;
    }
};