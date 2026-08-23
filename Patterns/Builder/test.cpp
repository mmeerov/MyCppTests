#include <iostream>

#include "Builder.h"

int main()
{
   TcBuilder builder;
   TcAbstractProduct* prod1 = builder.BuildProd1(15, 25);
   TcAbstractProduct* prod2 = builder.BuildProd2(10, "GREEN");

   prod1->Print();
   prod2->Print();

   delete prod1;
   delete prod2;

   return (0);
}


// vim:sw=3:ts=3:et:
