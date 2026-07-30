

#include "node.h"
template <typename Type>

class LinkList
{
private:
    node<Type> *Head;
    int size; // for knowing how many nodes are there
public:
    LinkList() : Head(nullptr), size(0) {}
};