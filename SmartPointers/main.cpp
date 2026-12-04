#include "MySharedPtr.hpp"
#include <iostream>
#include <memory>

int main()
{
    TcMySharedPtr<int> sharedPtr(new int(42));
    
    std::cout << "Value: " << *sharedPtr << std::endl;
    sharedPtr.PrintCounts();

    TcMySharedPtr<int> anotherSharedPtr = sharedPtr;
    sharedPtr.PrintCounts();
    anotherSharedPtr.PrintCounts();
    std::cout << "Value from anotherSharedPtr: " << *anotherSharedPtr << std::endl;

    TcMySharedPtr<int> movedSharedPtr = std::move(sharedPtr);
    sharedPtr.PrintCounts();
    movedSharedPtr.PrintCounts();
    anotherSharedPtr.PrintCounts();

    TcMySharedPtr<int> assignedSharedPtr(make_shared<int>(new int(100)));
    assignedSharedPtr.PrintCounts();

    return 0;
}