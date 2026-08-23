#include "MyClass.h"
#include <algorithm>

using namespace std;

int main()
{
    MyClass objClass(5);
    objClass.push_back(6);

    objClass[4] = 44;

    objClass.print();
    
    for (int i=0; i < objClass.getSize(); ++i) {
	    objClass[i] = i * 2;
    }

    int j = 0;
    for (auto &x: objClass) {
	    cout << j++ << ":" << x << endl;
    }

    MyClass::iterator it = find (objClass.begin(), objClass.end(), 8);

    if (it != objClass.end())
	    cout << "Found!\n";

    MyClass anotherObj(10);
    MyClass::iterator it1 = anotherObj.begin();
    auto it2 = anotherObj.begin();

    if (it != it1)
	    cout << "it and it1 are NOT equal!\n";

    if (it1 == it2)
	    cout << "it1 and it2 are equal!\n";

    return 0;
}
