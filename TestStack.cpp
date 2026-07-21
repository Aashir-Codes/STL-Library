#include <iostream>
#include "Stack.h"

void printSeparator(const std::string &testName)
{
    std::cout << "\n========================================\n";
    std::cout << "  TEST: " << testName << "\n";
    std::cout << "========================================\n";
}

int main()
{
    // -----------------------------------------------
    //  TEST 1: Basic Push and Print
    // -----------------------------------------------
    printSeparator("Push and Print");
    Stack<int> s(10);
    s.push(1);
    s.push(99);
    s.push(99999);
    s.push(7);
    std::cout << s;

    // -----------------------------------------------
    //  TEST 2: Top
    // -----------------------------------------------
    printSeparator("Top");
    std::cout << "Top element: " << s.top() << "\n";
    std::cout << "Top again (should be same): " << s.top() << "\n";

    // -----------------------------------------------
    //  TEST 3: Pop
    // -----------------------------------------------
    printSeparator("Pop");
    std::cout << "Popping top element...\n";
    s.pop();
    std::cout << "New top after pop: " << s.top() << "\n";
    std::cout << s;

    // -----------------------------------------------
    //  TEST 4: Size
    // -----------------------------------------------
    printSeparator("Size");
    std::cout << "Current size: " << s.size() << "\n";

    // -----------------------------------------------
    //  TEST 5: is_empty
    // -----------------------------------------------
    printSeparator("is_empty");
    std::cout << "Is empty (should be 0): " << s.is_empty() << "\n";

    // -----------------------------------------------
    //  TEST 6: Flush
    // -----------------------------------------------
    printSeparator("Flush");
    s.flush();
    std::cout << "After flush...\n";
    std::cout << "Is empty (should be 1): " << s.is_empty() << "\n";
    std::cout << "Size after flush (should be 0): " << s.size() << "\n";

    // -----------------------------------------------
    //  TEST 7: is_full
    // -----------------------------------------------
    printSeparator("is_full");
    Stack<int> smallStack(3);
    smallStack.push(1);
    smallStack.push(2);
    smallStack.push(3);
    std::cout << "Is full after 3 pushes into capacity 3 (should be 1): "
              << smallStack.is_full() << "\n";
    smallStack.push(4); // vector will resize
    std::cout << "Is full after 4th push - vector resized (should be 0): "
              << smallStack.is_full() << "\n";

    // -----------------------------------------------
    //  TEST 8: Exception - pop on empty stack
    // -----------------------------------------------
    printSeparator("Exception: pop on empty stack");
    Stack<int> emptyStack;
    try
    {
        emptyStack.pop();
        std::cout << "ERROR: No exception was thrown!\n";
    }
    catch (const std::runtime_error &e)
    {
        std::cout << "Caught expected exception: " << e.what() << "\n";
    }

    // -----------------------------------------------
    //  TEST 9: Exception - top on empty stack
    // -----------------------------------------------
    printSeparator("Exception: top on empty stack");
    try
    {
        emptyStack.top();
        std::cout << "ERROR: No exception was thrown!\n";
    }
    catch (const std::runtime_error &e)
    {
        std::cout << "Caught expected exception: " << e.what() << "\n";
    }

    // -----------------------------------------------
    //  TEST 10: String Stack
    // -----------------------------------------------
    printSeparator("String Stack (template test)");
    Stack<std::string> strStack(5);
    strStack.push("hello");
    strStack.push("world");
    strStack.push("stack");
    std::cout << "Top of string stack: " << strStack.top() << "\n";
    strStack.pop();
    std::cout << "After pop, top is: " << strStack.top() << "\n";

    // -----------------------------------------------
    //  TEST 11: Double Stack
    // -----------------------------------------------
    printSeparator("Double Stack (template test)");
    Stack<double> dblStack(5);
    dblStack.push(3.14);
    dblStack.push(2.71);
    dblStack.push(1.41);
    std::cout << dblStack;

    std::cout << "\n All tests completed.\n";

    return 0;
}