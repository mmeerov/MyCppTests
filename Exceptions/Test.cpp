#include <iostream>
#include <exception>
#include <stdexcept>

using namespace std;

/* If exception is generated in ctor, but caught in a caller,
   then the object is not created and dtor is not called.
   As well, new-operator will not allocate memory.

 * The program is aborted if:
   - ctor (or other function) generates unexpected exception
     (i.e. not listed in declaration)
   - Exception is not caught by caller during stack unwinding
 */

class TcClass
{
public:
	//TcClass() throw (int)
	TcClass()
	{
		cout << "ctor TcClass" << endl;
		//throw 10;
		ThrowInt();
	}

	~TcClass()
	{
		cout << "dtor TcClass" << endl;
	}

	//void ThrowInt() throw (int);
	void ThrowInt();
};


//void TcClass::ThrowInt() throw (int)
void TcClass::ThrowInt()
{
    try {
        cout << "Throwing int" << endl;
        throw 10;
    }
    catch (int &ex) {
        cout << "Caught int exception: " << ex << endl;
    }

    //cout << "Throwing string" << endl;
    //throw string("My exception");
}

int main ()
{
    TcClass *p = NULL;
    try {
	    p = new (TcClass);
    }
    catch (int &ex) {
        cout << "Caught int exception: " << ex << endl;
    }
    catch (...) {
        cout << "Default catch block" << endl;
    }

    cout << "p=" << p << endl;

    if (p)
	    delete p;

    try {
	    throw logic_error("Logic error occured");
    }
    //catch (exception &ex) {
    catch (exception ex) {
	    cout << ex.what() << endl;
    }
    return (0);
}
