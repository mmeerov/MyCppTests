#include <iostream>
#include <memory>

class TcContolBlock
{
private:
    u_int8_t m_weakCount;
    u_int8_t m_refCount;

public:
    TcContolBlock();
    ~TcContolBlock();

    u_int8_t GetWeakCount() { return m_weakCount; }
    u_int8_t GetRefCount() { return m_refCount; }

    void IncrementRefCount() { ++m_refCount; }
    void IncrementWeakCount() { ++m_weakCount; }

    void DecrementRefCount() { --m_refCount; }
    void DecrementWeakCount() { --m_weakCount; }

    void ResetCounts() { m_weakCount = 0; m_refCount = 0; }

    void PrintCounts() const
    {
        std::cout << "Weak Count: " << static_cast<int>(m_weakCount)
                  << ", Ref Count: " << static_cast<int>(m_refCount) << std::endl;
    }
};

TcContolBlock::TcContolBlock()
: m_weakCount(0), m_refCount(0)
{
}

TcContolBlock::~TcContolBlock()
{
}

/// @brief A simple shared pointer implementation
/// @tparam T 
template <typename T>
class TcMySharedPtr
{
public:
    TcMySharedPtr() = delete;

    TcMySharedPtr(T* ptr);

    TcMySharedPtr(const TcMySharedPtr<T>& other);
    TcMySharedPtr<T>& operator=(const TcMySharedPtr<T>& other);

    TcMySharedPtr(TcMySharedPtr<T>&& other);
    TcMySharedPtr<T>& operator=(TcMySharedPtr<T>&& other);

    ~TcMySharedPtr();

    void PrintCounts() const { if (m_pControlBlock) { m_pControlBlock->PrintCounts(); } }

    T& operator*() { return *m_pResource; }
    T* operator->() { return m_pResource; }

    //TODO:
    // Implement consructor and assignment operator for weak pointer
    // Implement a method to get the raw pointer
    // Implement swap() method
    // Implement reset() and reset(T* ptr) methods

private:
    T*             m_pResource;
    TcContolBlock* m_pControlBlock;
};

template <typename T>
TcMySharedPtr<T>::TcMySharedPtr(T* ptr)
: m_pResource(ptr)
{
    std::cout << "Constructor called for TcMySharedPtr\n";

    m_pControlBlock = new TcContolBlock();
    m_pControlBlock->IncrementRefCount();
}

template <typename T>
inline TcMySharedPtr<T>::TcMySharedPtr(const TcMySharedPtr<T> &other)
{
    if (this == &other)
    {
        return;
    }

    std::cout << "Copy constructor called for TcMySharedPtr\n";

    m_pResource = other.m_pResource;
    m_pControlBlock = other.m_pControlBlock;

    m_pControlBlock->IncrementRefCount();
}

template<typename T>
inline TcMySharedPtr<T>& TcMySharedPtr<T>::operator=(const TcMySharedPtr<T>& other)
{
    if (this != &other)
    {
        // Decrement the current object's reference count
        m_pControlBlock->DecrementRefCount();

        // If the current object's reference count reaches zero, delete the resource
        if (m_pControlBlock->GetRefCount() == 0)
        {
            delete m_pResource;
        }

        // Copy the resource pointer and control block from the other object
        m_pResource = other.m_pResource;
        m_pControlBlock = other.m_pControlBlock;

        // Increment the reference count for the new object
        m_pControlBlock->IncrementRefCount();
    }
    
    return *this;
}

template <typename T>
inline TcMySharedPtr<T>::TcMySharedPtr(TcMySharedPtr<T> &&other)
{
    if (this == &other)
    {
        return;
    }

    std::cout << "Move constructor called for TcMySharedPtr\n";

    m_pResource = std::move(other.m_pResource);
    m_pControlBlock = std::move(other.m_pControlBlock);

    other.m_pResource = nullptr;
    other.m_pControlBlock = nullptr;
}

template <typename T>
inline TcMySharedPtr<T> &TcMySharedPtr<T>::operator=(TcMySharedPtr<T> &&other)
{
    if (this == &other)
    {
        return *this;
    }

    std::cout << "Move assignment operator called for TcMySharedPtr\n";

    // Decrement the current object's reference count
    m_pControlBlock->DecrementRefCount();

    // If the current object's reference count reaches zero, delete the resource
    if (m_pControlBlock->GetRefCount() == 0)
    {
        delete m_pResource;
    }

    // Move the resource pointer and control block from the other object
    m_pResource = std::move(other.m_pResource);
    m_pControlBlock = std::move(other.m_pControlBlock);

    other.m_pResource = nullptr;
    other.m_pControlBlock = nullptr;

    return *this;
}

template <typename T>
TcMySharedPtr<T>::~TcMySharedPtr()
{
    std::cout << "Destructor called for TcMySharedPtr\n";

    if (m_pControlBlock && m_pControlBlock->GetRefCount() == 0)
    {
        std::cout << "Deleting resource in destructor\n";
        delete m_pResource;
        delete m_pControlBlock;
        m_pResource = nullptr;
        m_pControlBlock = nullptr;
    }
}

template <typename T>
TcMySharedPtr<T> make_shared(const T& value)
{
    std::cout << "make_shared called\n";

    return TcMySharedPtr<T>(new T(value));
}