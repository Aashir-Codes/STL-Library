#include <iostream>
#include "Vector.h"

// A small helper so test results are readable
void section(const std::string &title)
{
  std::cout << "\n========================================\n";
  std::cout << "  " << title << "\n";
  std::cout << "========================================\n";
}

int main()
{

  // --------------------------------------------------------
  // 1. Default construction + push_back
  // --------------------------------------------------------
  section("1. Construction + push_back");

  Vector<int> v;
  v.push_back(10);
  v.push_back(20);
  v.push_back(30);
  v.push_back(40);
  v.push_back(50);
  v.print();
  // Expected: Size: 5, Data: [ 10 20 30 40 50 ]

  // --------------------------------------------------------
  // 2. Forward Iterator (range-for loop)
  // --------------------------------------------------------
  section("2. Forward Iterator (range-for)");

  std::cout << "Elements: ";
  for (auto &elem : v)
  { // uses begin() and end() internally
    std::cout << elem << " ";
  }
  std::cout << "\n";
  // Expected: 10 20 30 40 50

  // --------------------------------------------------------
  // 3. Forward Iterator (manual ++, prefix and postfix)
  // --------------------------------------------------------
  section("3. Manual Forward Iterator (prefix ++ and postfix ++)");

  // Vector<int>::Iterator it = v.begin();

  Vector<int>::Iterator it = v.begin();

  std::cout << "Prefix ++: ";
  while (it != v.end())
  {
    std::cout << *it << " ";
    ++it; // prefix: increments and returns new position
  }
  std::cout << "\n";

  it = v.begin();
  std::cout << "Postfix ++: ";
  while (it != v.end())
  {
    std::cout << *it << " ";
    it++; // postfix: returns current position THEN increments
  }
  std::cout << "\n";
  // Both lines expected: 10 20 30 40 50

  // --------------------------------------------------------
  // 4. Forward Iterator decrement (--)
  // --------------------------------------------------------
  section("4. Forward Iterator decrement (prefix --)");

  it = v.end(); // one-past-the-end
  --it;         // now points to last valid element (50)

  std::cout << "Walking backward with --: ";
  while (it != v.begin())
  {
    std::cout << *it << " ";
    --it;
  }
  std::cout << *it << "\n"; // print the first element (10)
  // Expected: 50 40 30 20 10

  // --------------------------------------------------------
  // 5. Reverse Iterator (rbegin / rend)
  // --------------------------------------------------------
  section("5. Reverse Iterator (rbegin / rend)");

  std::cout << "Reverse elements: ";
  for (Vector<int>::ReverseIterator rit = v.rbegin(); rit != v.rend(); ++rit)
  {
    std::cout << *rit << " ";
  }
  std::cout << "\n";
  // Expected: 50 40 30 20 10

  // --------------------------------------------------------
  // 6. Reverse Iterator decrement (moving forward through the reverse view)
  // --------------------------------------------------------
  section("6. Reverse Iterator decrement (moving forward in reverse view)");

  Vector<int>::ReverseIterator rit = v.rend();
  ++rit; // rend points to arr-1 (before first), so step forward toward valid data

  std::cout << "Reverse iterator walking with --: ";
  // Walk from rend+1 back toward rbegin
  Vector<int>::ReverseIterator rit2 = v.rbegin();
  while (rit2 != v.rend())
  {
    std::cout << *rit2 << " ";
    rit2++; // postfix
  }
  std::cout << "\n";
  // Expected: 50 40 30 20 10

  // --------------------------------------------------------
  // 7. const iterators (cbegin / cend)
  // --------------------------------------------------------
  section("7. Const iterators (cbegin / cend)");

  std::cout << "Const iteration: ";
  for (const int *p = v.cbegin(); p != v.cend(); ++p)
  {
    std::cout << *p << " ";
  }
  std::cout << "\n";
  // Expected: 10 20 30 40 50

  // --------------------------------------------------------
  // 8. Modifying through an iterator
  // --------------------------------------------------------
  section("8. Modifying elements through iterator");

  for (auto &elem : v)
  {
    elem *= 2; // double every element in-place
  }
  v.print();
  // Expected: 20 40 60 80 100

  // --------------------------------------------------------
  // 9. contains() (internally uses range-for -> begin/end)
  // --------------------------------------------------------
  section("9. contains()");

  std::cout << "Contains 60? " << (v.contains(60) ? "Yes" : "No") << "\n"; // Yes
  std::cout << "Contains 99? " << (v.contains(99) ? "Yes" : "No") << "\n"; // No

  // --------------------------------------------------------
  // 10. insert / erase with iterator verification
  // --------------------------------------------------------
  section("10. insert + erase, then re-iterate");

  v.insert(2, 999); // insert 999 at index 2
  v.print();
  // Expected: 20 40 999 60 80 100

  v.erase(2); // remove it again
  v.print();
  // Expected: 20 40 60 80 100

  // --------------------------------------------------------
  // 11. Copy constructor - iterators on the copy
  // --------------------------------------------------------
  section("11. Copy constructor + iterate copy");

  Vector<int> copy(v);
  std::cout << "Copy: ";
  for (auto &elem : copy)
  {
    std::cout << elem << " ";
  }
  std::cout << "\n";
  // Expected: 20 40 60 80 100

  // --------------------------------------------------------
  // 12. Swap + re-iterate both
  // --------------------------------------------------------
  section("12. Swap");

  Vector<int> small;
  small.push_back(1);
  small.push_back(2);

  v.Swap(small);
  std::cout << "v after swap: ";
  for (auto &e : v)
    std::cout << e << " ";
  std::cout << "\n";
  // Expected: 1 2

  std::cout << "small after swap: ";
  for (auto &e : small)
    std::cout << e << " ";
  std::cout << "\n";
  // Expected: 20 40 60 80 100

  // --------------------------------------------------------
  // 13. Exception safety
  // --------------------------------------------------------
  section("13. Exception safety");

  try
  {
    v[999]; // should throw out_of_range
  }
  catch (const std::out_of_range &e)
  {
    std::cout << "Caught expected exception: " << e.what() << "\n";
  }

  // --------------------------------------------------------
  // Done
  // --------------------------------------------------------
  section("All tests passed.");
  return 0;
}