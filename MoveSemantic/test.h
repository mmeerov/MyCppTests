#include <iostream>

class TcClass
{
  public:
    TcClass () { std::cout << "Ctor TcClass()\n"; }

    TcClass (const TcClass&): m_num(3) { std::cout << "Copy Ctor TcClass()\n"; }

    TcClass (TcClass&&) noexcept : m_num(2) { std::cout << "Move Ctor TcClass()\n"; }

    ~TcClass () { std::cout << "Dtor TcClass(" << m_num << ")\n"; }

  private:
    int m_num = 1;
};
