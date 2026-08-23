// move constructor/assignment
#include <iostream>
#include <string>

/* In some cases compiler can optimize the code and
   avoid calling move constructors (see C++ spec p.12.8.31/32)
   To disable this optimization "-fno-elide-constructors" flag
   should be added
*/

using namespace std;

class Example6
{
  private:
    string* ptr;

  public:
    Example6 (const string& str) : ptr(new string(str)) { cout << "ctor(string)\n"; }
    ~Example6 () { delete ptr; }
    
    // move constructor
    Example6 (Example6&& x) : ptr(x.ptr) { cout << "Move ctor()\n";  x.ptr=nullptr; }
    
    // move assignment
    Example6& operator= (Example6&& x)
    {
      cout << "Move operator=\n";

      delete ptr; 
      ptr = x.ptr;
      x.ptr=nullptr;

      return *this;
    }

    // access content:
    const string& content() const { return *ptr; }
    
    // returns by value. move constructing is used
    Example6 operator+ (const Example6& rhs)
    {
      cout << "operator+: ";

      return Example6 (content() + rhs.content());
    }

   Example6& operator+= (const Example6& rhs)
   {
      cout << "operator+=\n";

      *ptr += rhs.content();

      return *this; 
   }
};


int main ()
{
  Example6 foo ("Exam");
  cout << endl;

  Example6 bar = Example6("ple");   // move-construction
  cout << endl;
  
  foo = foo + bar;                  // move construction (operator+) and assignment
  cout << endl;

  foo += bar;                       // no construction, no assignment

  cout << "foo's content: " << foo.content() << '\n';

  return 0;
}

