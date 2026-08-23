#include <iostream>

/* Default ctor and dtor should be private
 * Copy ctor and operator= should be restricted
 * It's better to restrict move ctor (see bug example)
 *
 */
using std::cout;

class TcSingleton
{
   private:
      TcSingleton() { cout << "Private ctor()\n"; }
      ~TcSingleton() { cout << "Private dtor()\n"; }

      static TcSingleton* pToClass;

      int m_status = 0;

   public:
      TcSingleton(const TcSingleton&) = delete;
      TcSingleton& operator= (const TcSingleton&) = delete;

      static TcSingleton& getInstance()
      {
         if (!pToClass)
         {
            static TcSingleton refToClass;
            pToClass = &refToClass;
         }

         return *pToClass;
      }

      static TcSingleton* getInstanceByPtr()
      {
         if (!pToClass)
         {
            static TcSingleton refToClass;
            pToClass = &refToClass;
         }

         return pToClass;
      }

      void SetStatus(int status) { m_status = status; };

      void Print(const std::string str = "") { cout << "Print(): [" << str << "] status=" << m_status <<"\n"; }

      void PrintConst() const{ cout << "PrintConst(): status=" << m_status <<"\n"; }
};


TcSingleton* TcSingleton::pToClass = nullptr;


int main()
{
   // accessing by pointer
   TcSingleton::getInstanceByPtr()->Print("Accessing by pointer");

   // IMPORTANT: the instance MUST be created as reference
   //            because copy ctor is deleted
   TcSingleton& refSingleton = TcSingleton::getInstance();
   refSingleton.Print();
   refSingleton.SetStatus(1);
   // the same as
   TcSingleton::getInstance().Print();

   // To move the reference of the class you should use rvalue-referece
   TcSingleton&& refSingleton2 = std::move(refSingleton);
   refSingleton2.SetStatus(2);
   refSingleton2.Print();

   // If moving reference to the class to const reference, the methods
   // called by user must be const
   const TcSingleton& refSingleton3 = std::move(refSingleton2);
   //refSingleton3.SetStatus(3); // cannot be used
   refSingleton3.PrintConst();

   // BUG EXAMPLE
   // Moved references are still available, so it's better to restrict move ctor
   refSingleton.Print("Accessing by moved reference");
   refSingleton2.Print("Accessing by moved reference");

   return (0);
}

// vim:st=3:sw=3:et:
