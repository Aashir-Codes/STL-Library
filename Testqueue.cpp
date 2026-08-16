#include <iostream>
#include "queue.h"

void printSeparator(const std::string &title)
{
    std::cout << "\n===== " << title << " =====\n";
}

int main()
{
    // ─── Test 1: Default constructor ───
    printSeparator("Test 1: Default Constructor");
    queue<int> q1;
    std::cout << "Created empty queue\n";
    std::cout << "empty(): " << (q1.empty() ? "true" : "false") << "\n";
    std::cout << "size():  " << q1.size() << "\n";
    std::cout << q1 << "\n";

    // ─── Test 2: Sized constructor ───
    printSeparator("Test 2: Sized Constructor");
    queue<int> q2(10);
    std::cout << "Created queue with reserved size 10\n";
    std::cout << "empty(): " << (q2.empty() ? "true" : "false") << "\n";
    std::cout << "size():  " << q2.size() << "\n";

    // ─── Test 3: push() ───
    printSeparator("Test 3: push()");
    q1.push(10);
    q1.push(20);
    q1.push(30);
    q1.push(40);
    std::cout << "Pushed 10, 20, 30, 40\n";
    std::cout << q1 << "\n";
    std::cout << "size():  " << q1.size() << "\n";
    std::cout << "empty(): " << (q1.empty() ? "true" : "false") << "\n";

    // ─── Test 4: front() and back() ───
    printSeparator("Test 4: front() and back()");
    std::cout << "front(): " << q1.front() << " (expected 10)\n";
    std::cout << "back():  " << q1.back() << " (expected 40)\n";

    // ─── Test 5: pop() ───
    printSeparator("Test 5: pop()");
    std::cout << "Before pop: " << q1 << "\n";
    q1.pop();
    std::cout << "After pop:  " << q1 << "\n";
    std::cout << "front() is now: " << q1.front() << " (expected 20)\n";

    // ─── Test 6: FIFO order ───
    printSeparator("Test 6: FIFO Order");
    queue<int> q3;
    q3.push(1);
    q3.push(2);
    q3.push(3);
    std::cout << "Pushed 1, 2, 3 — popping in order:\n";
    while (!q3.empty())
    {
        std::cout << "  front(): " << q3.front() << " -> pop()\n";
        q3.pop();
    }
    std::cout << "Queue is now empty\n";

    // ─── Test 7: String queue ───
    printSeparator("Test 7: String Queue");
    queue<std::string> qs;
    qs.push("apple");
    qs.push("banana");
    qs.push("cherry");
    std::cout << qs << "\n";
    std::cout << "front(): " << qs.front() << " (expected apple)\n";
    std::cout << "back():  " << qs.back() << " (expected cherry)\n";

    // ─── Test 8: Single element edge case ───
    printSeparator("Test 8: Single Element");
    queue<int> q4;
    q4.push(99);
    std::cout << "Pushed one element: 99\n";
    std::cout << "front(): " << q4.front() << " (expected 99)\n";
    std::cout << "back():  " << q4.back() << " (expected 99)\n";
    q4.pop();
    std::cout << "After pop — empty(): " << (q4.empty() ? "true" : "false") << "\n";

    // ─── Test 9: Exception on empty pop() ───
    printSeparator("Test 9: Exception — pop() on Empty");
    queue<int> q5;
    try
    {
        q5.pop();
        std::cout << "ERROR: should have thrown\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "Caught expected exception: " << e.what() << "\n";
    }

    // ─── Test 10: Exception on empty front() ───
    printSeparator("Test 10: Exception — front() on Empty");
    try
    {
        q5.front();
        std::cout << "ERROR: should have thrown\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "Caught expected exception: " << e.what() << "\n";
    }

    // ─── Test 11: Exception on empty back() ───
    printSeparator("Test 11: Exception — back() on Empty");
    try
    {
        q5.back();
        std::cout << "ERROR: should have thrown\n";
    }
    catch (const std::exception &e)
    {
        std::cout << "Caught expected exception: " << e.what() << "\n";
    }

    // ─── Test 12: Negative Size Constructor ───
    printSeparator("Test 12: Negative Size Constructor");
    try
    {
        queue<int> q6(-5);
        std::cout << "Created queue with size -5 (should be handled safely)\n";
        std::cout << "empty(): " << (q6.empty() ? "true" : "false") << "\n";
        q6.push(7);
        std::cout << "Pushed 7 — front(): " << q6.front() << "\n";
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << "Caught expected exception: " << e.what() << "\n";
    }
    return 0;
}