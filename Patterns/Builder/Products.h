#include <iostream>

using std::cout;
using std::string;

class TcBuilder;

class TcAbstractProduct
{
	protected:
		string m_name;
      int m_price;

	public:
      TcAbstractProduct(const string& name, int& price)
         : m_name(name), m_price(price)
      {
      } 

		virtual void Print() = 0;

      virtual ~TcAbstractProduct()
      {
      }
};


class TcProd1 : public TcAbstractProduct
{
   friend class TcBuilder;

   private:
      int m_size;

   public:
      TcProd1(const string& name, int& price)
         : TcAbstractProduct(name, price)
      {
      }

      void Print()
      {
         cout << m_name << ": "
              << "price=" << m_price 
              << " size=" << m_size << "\n";
      }
};

class TcProd2 : public TcAbstractProduct
{
   friend class TcBuilder;

   private:
      string m_colour;

   public:
      TcProd2(const string& name, int& price)
         : TcAbstractProduct(name, price)
      {
      }

      void Print()
      {
         cout << m_name << ": "
              << "price=" << m_price
              << " colour=" << m_colour << "\n";
      }
};


// vim:sw=3:ts=3:et:
