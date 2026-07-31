
#include <exception>
#include <stdexcept>
#include "node.h"
#include <iostream>
template <typename Type>

class LinkList
{
private:
    node<Type> *Head;
    int size; // for knowing how many nodes are there
public:
    LinkList() : Head(nullptr), size(0) {};

    node<Type> *get_head() const { return Head; }

    void insert_at_front(Type _value)
    {
        node<Type> *NewNode = new node<Type>(_value);
        NewNode->assign_ptr(Head);
        Head = (NewNode);
        size++;
    }

    void insert_at_back(Type _value)
    {
        node<Type> *NewNode = new node<Type>(_value);

        // ## IF LinkList is Empty Case

        if (Head == nullptr)
        {
            Head = NewNode;
            size++;
            return;
        }

        node<Type> *current = Head;

        while (current->get_ptr() != nullptr)
        {
            current = current->get_ptr();
        }
        current->assign_ptr(NewNode);

        size++;
    }

    void insert_At(int position, Type _value)
    {
        if (position > size || position < 0)
        {
            throw(std::invalid_argument("out of range!"));
        }

        node<Type> *NewNode = new node<Type>(_value);

        if (Head == nullptr)
        {
            Head = NewNode;
            size++;
            return;
        }

        node<Type> *current = Head;
        for (int i = 0; i < position - 1; i++)
        {
            current = current->get_ptr();
        }

        NewNode->assign_ptr(current->get_ptr());
        current->assign_ptr(NewNode);
        size++;
    }

    friend std::ostream &operator<<(std::ostream &out, const LinkList &other)
    {
        out << "[ ";
        node<Type> *current = other.get_head();

        while (current != nullptr)
        {
            out << current->get_value() << " ";
            current = current->get_ptr();
        }

        out << "] \n";

        return out;
    }

    int get_size() const { return size; }

    bool empty() const { return size == 0; }

    // ---------------------------------------------------------------
    //                          DESTRUCTOR
    // ---------------------------------------------------------------

    ~LinkList()
    {

        node<Type> *current = Head;

        while (current != nullptr)
        {
            node<Type> *temp = current;
            current = current->get_ptr();
            delete temp;
        }
        size = 0;
    }

    void delete_at_front()
    {
        if (Head == nullptr)
        {
            throw std::underflow_error("List is empty!");
        }
        node<Type> *temp = Head;
        Head = Head->get_ptr();
        delete temp;
        size--;
    }

    void delete_at_back()
    {
        if (Head == nullptr)
        {
            throw std::underflow_error("List is empty!");
        }
        if (Head->get_ptr() == nullptr)
        {
            delete Head;
            Head = nullptr;
            size--;
            return;
        }
        node<Type> *current = Head;
        for (int i = 0; i < size - 2; i++)
        {
            current = current->get_ptr();
        }

        node<Type> *temp = current->get_ptr();

        current->assign_ptr(nullptr);

        delete temp;
        size--;
    }

    void delete_at(int position)
    {
        if (Head == nullptr)
        {
            throw std::underflow_error("List is empty!");
        }

        if (position >= size || position < 0)
        {
            throw(std::invalid_argument("out of range!"));
        }

        if (position == 0)
        {
            delete_at_front();
            return;
        }

        node<Type> *current = Head;
        for (int i = 0; i < position - 1; i++)
        {
            current = current->get_ptr();
        }

        node<Type> *temp = current->get_ptr();
        current->assign_ptr(temp->get_ptr());
        delete temp;
        size--;

        /*
        Well start form zero to one less position then position
        then save the last position
        */
    }

    void delete_by_value(Type value)
    {
        if (Head == nullptr)
        {
            throw(std::underflow_error("List is empty!"));
        }

        node<Type> *current = Head;

        int index = -1;

        for (int i = 0; i < size; i++)
        {
            if (current->get_value() == value)
            {
                index = i;
                break;
            }

            current = current->get_ptr();
        }

        if (index == -1)
        {
            throw(std::invalid_argument("Value is not available in the Link List!"));
        }

        delete_at(index);
    }

    int search(Type value)
    {

        if (Head == nullptr)
        {
            throw(std::underflow_error("List is empty!"));
        }

        node<Type> *current = Head;

        for (int i = 0; i < size; i++)
        {
            if (current->get_value() == value)
            {
                return i;
            }

            current = current->get_ptr();
        }

        throw(std::invalid_argument("Value is not available in the Link List!"));
    }
};