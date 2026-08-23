#include <vector>
#include <iostream>

using namespace std;

class MyClass
{
private:
    /* data */
    vector<int> m_iVec;

public:
    class iterator {
	    private:
		    int m_currPos;
		    MyClass &m_refClass;

	    public:
		    using iterator_category = std::bidirectional_iterator_tag;
		    using value_type = int;
		    using pointer = int*;
		    using reference = int&;
		    using difference_type = int;

		    iterator (int pos, MyClass &aClass) : m_currPos(pos), m_refClass(aClass) {}

		    iterator &operator++ () {
			    if (m_currPos < m_refClass.getSize())
				    ++m_currPos;
			    return *this;
		    }

		    int &operator* () {
			    return m_refClass[m_currPos];
		    }

		    bool operator== (const iterator &rh) const {
			    //return m_currPos == rh.m_currPos;
			    return &(this->m_refClass) == &(rh.m_refClass) && m_currPos == rh.m_currPos;
		    }

		    bool operator!= (const iterator &rh) const {
			    //cout << "this=" << &(this->m_refClass) << " rh=" << &(rh.m_refClass) << endl;
			    return !(*this == rh);
		    }
    };

public:
    MyClass() {
	    cout << "MyClass() default ctor\n";
    }

    MyClass(int size) : m_iVec(size) {
	    cout << "MyClass(int) ctor\n";
    }

    ~MyClass() {
	    cout << "~MyClass() dtor\n";
    }

    iterator begin() {
	    return iterator(0, *this);
    }

    iterator end() {
	    return iterator(this->getSize(), *this);
    }

    int getSize() {
	    return m_iVec.size();
    }

    int &operator[] (int pos) {
	    return m_iVec[pos];
    }

    void push_back(int num) {
	    m_iVec.push_back(num);
    }

    void print () {
        for (int i: m_iVec) {
            cout << i << "\n";
        }
    }
};

// MyClass::MyClass(/* args */)
// {
// }

// MyClass::~MyClass()
// {
// }
