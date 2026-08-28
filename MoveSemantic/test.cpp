#include "test.h"
#include <vector>

int main()
{
   std::vector<TcClass> myVec;
   myVec.reserve(2); // force the next push_back to reallocate
   myVec.push_back(TcClass());
   myVec.emplace_back();
   std::cout << "--- second push_back triggers reallocation ---\n";
   myVec.push_back(TcClass());

   //TcClass obj;
}
