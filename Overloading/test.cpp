// move_and_copy_constructors_and_assignment
#include <iostream>       // std::cin, std::cout

/* In some cases compiler can optimize the code and
   avoid calling move constructors (see C++ spec p.12.8.31/32)
   To disable this optimization "-fno-elide-constructors" flag
   should be added
*/

class A {
public:
   A () : m_num (0), m_str("") {
       std::cout << "Default ctor\n";
   }
   
   A (int num) : m_num(num) {
       std::cout << "A(int) ctor\n";
   }
   
   A (const A& other)
   {
       std::cout << "Copy ctor\n";
       
       this->m_num = other.m_num;
   }
   
   A (const A&& other)
   {
       std::cout << "Move ctor\n";
       this->m_num = other.m_num;
   }
   
   //
   const A& operator= (const A& other)
   {
       std::cout << "Const copy operator=\n";
       this->m_num = other.m_num;
       
       return *this;
   }
   
   const A& operator= (const A&& other)
   {
       std::cout << "Const move operator=\n";
       this->m_num = std::move(other.m_num);
       
       return *this;
   }

   //
   int getNum() const { return this->m_num; }
   
private:
   int m_num;
   std::string m_str;
};


std::ostream& operator<< (std::ostream& out, const A& a)
{
    out << "num=" << a.getNum() << std::endl;
    
    return out;
}

// move constructor is called if function returns by value (not ref)
A foo (int num)
{
    return A(num); // A(int)
}

//
int main ()
{
  A a1(5), a2, a3;
  
  a3 = a2 = a1; // copy operator= (twice)
  
  std::cout << a1;
  std::cout << a2;
  std::cout << a3;
  std::cout << std::endl;

  A a4 = foo(22); // move constructing (see note above)
  std::cout << std::endl;

  a4 = foo(33);  // move assignment
  std::cout << a4;
  
  return 0;
}

