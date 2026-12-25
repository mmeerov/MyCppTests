#include "MySharedPtr.hpp"
#include "MyUniquePtr.hpp"
#include <iostream>
#include <memory>

int main()
{
    // Unique pointer
    TcMyUniquePtr<int> uniqPtrInt (new int(50));
    uniqPtrInt.print();
    *uniqPtrInt = 100;
    uniqPtrInt.print();

    // Shared pointer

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

    TcMySharedPtr<int> assignedSharedPtr(make_shared<int>(120));
    assignedSharedPtr.PrintCounts();

    return 0;
}