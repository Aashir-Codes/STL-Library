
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
    //<--------------------------------------------------------------------------->
    //                             CONSTRUCTOR
    //<--------------------------------------------------------------------------->

    LinkList() : Head(nullptr), size(0) {};

    //<--------------------------------------------------------------------------->
    //                               GETTERS
    //<--------------------------------------------------------------------------->

    node<Type> *get_head() const { return Head; }
    int get_size() const { return size; }

    Type get_at(int position)
    {
        if (Head == nullptr)
        {
            throw std::underflow_error("List is empty!");
        }

        if (position >= size || position < 0)
        {
            throw(std::invalid_argument("out of range!"));
        }

        node<Type> *current = Head;

        for (int i = 0; i < position; i++)
        {
            current = current->get_ptr();
        }

        return current->get_value();
    }

    //<--------------------------------------------------------------------------->
    //                               INSERT
    //<--------------------------------------------------------------------------->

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

    //<--------------------------------------------------------------------------->
    //                          FRIEND FUNCTION
    //<--------------------------------------------------------------------------->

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

    //<--------------------------------------------------------------------------->
    //                               UTILITIES
    //<--------------------------------------------------------------------------->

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

    //<--------------------------------------------------------------------------->
    //                              DELETE
    //<--------------------------------------------------------------------------->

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

    //<--------------------------------------------------------------------------->
    //                              SEARCH
    //<--------------------------------------------------------------------------->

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

    //<--------------------------------------------------------------------------->
    //                                 REVERSE
    //<--------------------------------------------------------------------------->

    // ## Reversing A LinkList
    /*
    current node address -> will be saved in pointer
    we go to next node

    we move our current pointer next node
    assign our previous node  address to the current node
    and take its address address in the variable


    so a current pointer to traverse
    we need the current pointer to move to next node before we assign the previous node address to
    the current node and then atke the address of the previous node and save it in the pointer and process remain same after wards

    so three pointers just like life past present and future here is
    * previous = nullptr at start
    * present = current node and Head at start
    * future  = 2nd node and


    space complexity o(1)
    time complexity  o(n)

    */

    bool has_a_cycle()
    {
        node<Type> *slow = Head;
        node<Type> *fast = Head;

        while (fast != nullptr && fast->get_ptr() != nullptr)
        {
            slow = slow->get_ptr();
            fast = fast->get_ptr()->get_ptr();

            if (slow == fast)
            {
                return true;
            }
        }

        return false;
    }

    node<Type> *find_node()
    {
        if (!has_a_cycle())
        {
            throw(std::invalid_argument("Doesn't have a cycle"));
        }

        node<Type> *slow = Head;
        node<Type> *fast = Head;

        while (fast != nullptr && fast->get_ptr() != nullptr)
        {
            slow = slow->get_ptr();
            fast = fast->get_ptr()->get_ptr();

            if (slow == fast)
            {
                break;
            }
        }

        slow = Head;

        while (slow != fast)
        {
            slow = slow->get_ptr();
            fast = fast->get_ptr();
        }

        return slow;
    }

    void Reverse()
    {
        if (Head == nullptr)
        {
            throw(std::underflow_error("LinkList is empty !!!"));
        }

        node<Type> *previous = nullptr;
        node<Type> *current = Head;
        node<Type> *next = nullptr;

        while (current != nullptr)
        {
            next = current->get_ptr();
            current->assign_ptr(previous);
            previous = current;
            current = next;
        }

        Head = previous;
    }
};