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

	T* get() { return m_pResource; }

	T& operator*() { return *m_pResource; }
	T* operator->() { return m_pResource; }

	void print() const;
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
void TcMyUniquePtr<T>::print() const
{
	std::cout << "UniquePtr resource: address=" << this->m_pResource
	          << " value=" << *m_pResource << std::endl;
}
