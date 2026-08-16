#include <iostream>
#include "LinkList.h"

using namespace std;

int main()
{
    LinkList<int> l1{};

    for (int i = 0; i < 5; i++)
    {
        l1.insert_at_back(i);
    }

        cout << l1;
}