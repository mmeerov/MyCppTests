#include <iostream>

template <class T>
class TcMyUniquePtr
{
private:
	T* m_pResource = nullptr;

public:
	TcMyUniquePtr()                                = delete;
	TcMyUniquePtr(const TcMyUniquePtr&)            = delete;
	TcMyUniquePtr& operator=(const TcMyUniquePtr&) = delete;

	TcMyUniquePtr(T* ptr);

	~TcMyUniquePtr();

	void print();
};


template <class T>
TcMyUniquePtr<T>::TcMyUniquePtr(T* ptr)
: m_pResource (ptr)
{
}

template <class T>
TcMyUniquePtr<T>::~TcMyUniquePtr()
{
	delete m_pResource;
	m_pResource == nullptr;
}

template <class T>
void TcMyUniquePtr<T>::print()
{
	std::cout << "Pointer to resource is: " << this->m_pResource << std::endl;
}
