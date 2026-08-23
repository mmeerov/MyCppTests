#include <iostream>

#include "Products.h"

/* TODO
 - Add vector of created prods and delete pointers in dtor (instead of client's code)
   OR
   use unique_ptr instead of raw pointer
 - Use std:eval to specify names of the products
*/

using std::cout;
using std::string;

const string PROD_NAME_1("Prod1");
const string PROD_NAME_2("Prod2");

class TcBuilder
{
   public:
      TcAbstractProduct* BuildProd1(int price, int size)
      {
         TcProd1* prod = new TcProd1 (PROD_NAME_1, price);
         prod->m_size = size;

         return prod;
      }

      TcAbstractProduct* BuildProd2(int price, const char* colour)
      {
         TcProd2* prod = new TcProd2 (PROD_NAME_2, price);
         prod->m_colour = colour;

         return prod;
      }
};


// vim:sw=3:ts=3:et:
