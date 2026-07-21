#include <iostream>
#include "Stack.h"
#include <string.h>
using namespace std;

int main()
{

    char arr[] = {'[', '(', ')', ']'};

    Stack<char> tracker;

    for (int i = 0; i < 4; i++)
    {
        if (arr[i] == '[' or arr[i] == '(')
        {
            tracker.push(arr[i]);
            continue;
        }

        if ((arr[i] == ']' and tracker.top() == '[') or (arr[i] == ')' and tracker.top() == '('))
            tracker.pop();
    }

    std::cout << "The given Array Validity: " << ((tracker.is_empty()) ? "Yes" : "No") << std::endl;

    return 0;
}