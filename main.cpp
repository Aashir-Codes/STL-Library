#include "Vector.h"
#include <exception>
#include <iostream>



int main()
{

  Vector<int>v3 (3,20);

  try
  {
     
    std::cout<<"Range based loop!"<<std::endl;
  for(int val : v3)
  {
    std::cout<<val<<" ";
  }

  }
  catch(...)
  {
   std::cout<<"Iterators Bnao benchood!\n";
  }

  std:: cout<<"\nOut of Try!!!"<<std::endl;
  for(int i=0;i<v3.get_size();i++)
  std::cout<<v3[i]<<" ";


}


int main2()
{
  Vector<int>v1;

  try{
    std::cout<<v1.front();
  }
  catch(std::invalid_argument &e)
  {
    std::cout<<e.what();
  }
v1.push_back(5);

std::cout<<"\n";

try{
    std::cout<<"The Element at front : "<<v1.front()<<std::endl;;
  }
  catch(std::invalid_argument &e)
  {
    std::cout<<e.what();
  }

  std:: cout<<"Clearing Vector!!!\n";
  v1.clear();

  std::cout<<"Accessing Back!"<<std::endl;
  try{
    std::cout<<v1.back();
  }
  catch(std::invalid_argument &e)
  {
    std::cout<<e.what();
  }
 
  return 0;
}


int main1() {
  // ── 1. DEFAULT CONSTRUCTOR ──────────────────────────────────────
  std::cout << "=== Default Constructor ===\n";
  Vector<int> v1;
  std::cout << "size: " << v1.get_size() << "\n";         // expected: 0
  std::cout << "capacity: " << v1.get_capacity() << "\n"; // expected: 1
  std::cout << "empty: " << v1.empty() << "\n";           // expected: 1

  // ── 2. SIZED CONSTRUCTOR ────────────────────────────────────────
  std::cout << "\n=== Sized Constructor ===\n";
  Vector<int> v2(5);
  std::cout << "size: " << v2.get_size() << "\n";         // expected: 0
  std::cout << "capacity: " << v2.get_capacity() << "\n"; // expected: 5

  // ── 3. PUSH BACK ────────────────────────────────────────────────
  std::cout << "\n=== push_back ===\n";
  for (int i = 1; i <= 5; i++)
    v1.push_back(i * 10);

  std::cout << "size: " << v1.get_size() << "\n"; // expected: 5
  std::cout << "capacity: " << v1.get_capacity()
            << "\n"; // expected: 8 (1→2→4→8)
  for (int *it = v1.begin(); it != v1.end(); ++it)
    std::cout << *it << " "; // expected: 10 20 30 40 50
  std::cout << "\n";

  // ── 4. POP BACK ─────────────────────────────────────────────────
  std::cout << "\n=== Pop_back ===\n";
  v1.Pop_back();
  std::cout << "size after pop: " << v1.get_size() << "\n"; // expected: 4
  for (int *it = v1.begin(); it != v1.end(); ++it)
    std::cout << *it << " "; // expected: 10 20 30 40
  std::cout << "\n";

  // ── 5. RESERVE ──────────────────────────────────────────────────
  std::cout << "\n=== reserve ===\n";
  v1.reserve(20);
  std::cout << "size: " << v1.get_size() << "\n"; // expected: 4  (unchanged)
  std::cout << "capacity: " << v1.get_capacity() << "\n"; // expected: 20

  // ── 6. RESIZE ───────────────────────────────────────────────────
  std::cout << "\n=== resize (grow) ===\n";
  v1.resize(7);
  std::cout << "size: " << v1.get_size() << "\n"; // expected: 7
  for (int *it = v1.begin(); it != v1.end(); ++it)
    std::cout << *it << " "; // expected: 10 20 30 40 0 0 0
  std::cout << "\n";

  std::cout << "\n=== resize (shrink) ===\n";
  v1.resize(2);
  std::cout << "size: " << v1.get_size() << "\n"; // expected: 2
  for (int *it = v1.begin(); it != v1.end(); ++it)
    std::cout << *it << " "; // expected: 10 20
  std::cout << "\n";

  // ── 7. COPY CONSTRUCTOR ─────────────────────────────────────────
  std::cout << "\n=== Copy Constructor ===\n";
  Vector<int> v3(v1);
  for (int *it = v3.begin(); it != v3.end(); ++it)
    std::cout << *it << " "; // expected: 10 20
  std::cout << "\n";

  // prove it's a deep copy — changing v3 must not affect v1
  v3.push_back(999);
  std::cout << "v1 size (must still be 2): " << v1.get_size() << "\n";
  std::cout << "v3 size (must be 3):       " << v3.get_size() << "\n";

  // ── 8. COPY ASSIGNMENT ──────────────────────────────────────────
  std::cout << "\n=== Copy Assignment ===\n";
  Vector<int> v4;
  v4 = v1;
  for (int *it = v4.begin(); it != v4.end(); ++it)
    std::cout << *it << " "; // expected: 10 20
  std::cout << "\n";

  // self assignment — must not crash
  v4 = v4;
  std::cout << "Self assign survived\n";

  // ── 9. SWAP ─────────────────────────────────────────────────────
  std::cout << "\n=== Swap ===\n";
  Vector<int> v5;
  v5.push_back(100);
  v5.push_back(200);

  Vector<int> v6;
  v6.push_back(1);
  v6.push_back(2);
  v6.push_back(3);

  v5.Swap(v6);
  std::cout << "v5 after swap: ";
  for (int *it = v5.begin(); it != v5.end(); ++it)
    std::cout << *it << " "; // expected: 1 2 3
  std::cout << "\n";

  std::cout << "v6 after swap: ";
  for (int *it = v6.begin(); it != v6.end(); ++it)
    std::cout << *it << " "; // expected: 100 200
  std::cout << "\n";

  // ── 10. CLEAR ───────────────────────────────────────────────────
  std::cout << "\n=== clear ===\n";
  v1.clear();
  std::cout << "size: " << v1.get_size() << "\n";         // expected: 0
  std::cout << "capacity: " << v1.get_capacity() << "\n"; // expected: 0
  std::cout << "empty: " << v1.empty() << "\n";           // expected: 1

  // push_back after clear — this is where your capacity==0 fix matters
  v1.push_back(42);
  std::cout << "push after clear: " << *v1.begin() << "\n"; // expected: 42

  // ── 11. EXCEPTION HANDLING ──────────────────────────────────────
  std::cout << "\n=== Exceptions ===\n";
  try {
    Vector<int> bad(-5);
  } catch (const std::invalid_argument &e) {
    std::cout << "Caught: " << e.what() << "\n"; // expected: caught
  }

  try {
    Vector<int> v7;
    v7.push_back(1);
    // v7.Shifting(99);                                       // out of range
  } catch (const std::out_of_range &e) {
    std::cout << "Caught: " << e.what() << "\n"; // expected: caught
  }

  std::cout << "\n=== All tests done ===\n";
  return 0;
}
