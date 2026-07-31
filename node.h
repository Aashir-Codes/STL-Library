

template <typename T>

class node
{
private:
    T value;
    node<T> *pointer;

public:
    node(T _value) : value(_value), pointer(nullptr) {};

    void assign_ptr(node<T> *ptr)
    {
        pointer = ptr;
    }

    node<T> *get_ptr() const { return pointer; }
    T get_value() const { return value; }
};