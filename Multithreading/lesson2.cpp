#include <thread>
#include <iostream>
#include <chrono>

using std::cout;
using std::endl;

static void SleepFunc(unsigned int dur)
{
    cout << "SleepFunc(): sleeping for " << dur << " seconds" << endl;
    std::this_thread::sleep_for (std::chrono::seconds(dur));
    cout << "SleepFunc(): done" << endl;
}

class cFunc
{
public:
    void operator() (unsigned int dur)
    {
        cout << "cFunc::operator(): sleeping for " << dur << " seconds" << endl;
        std::this_thread::sleep_for(std::chrono::seconds(dur));
        cout << "cFunc::operator(): done" << endl;
    }

    void sleep (unsigned int dur)
    {
        cout << "cFunc::sleep(): sleeping for " << dur << " seconds" << endl;
        std::this_thread::sleep_for(std::chrono::seconds(dur));
        cout << "cFunc::sleep(): done" << endl;
    }
};

auto lambdaFunc = [](unsigned int dur)
{
    cout << "lambda: sleeping for " << dur << " seconds" << endl;
    std::this_thread::sleep_for(std::chrono::seconds(dur));
    cout << "lambda: done" << endl;

    std::thread t1 (SleepFunc, 2);
    t1.join();
};

int main()
{
    cFunc funcObj;

    std::thread t1 (SleepFunc, 3);
    std::thread t2 (funcObj, 2);
    std::thread t3 (lambdaFunc, 4);
    std::thread t4 (&cFunc::sleep, &funcObj, 3);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    cout << "main(): done\n";
    
    return (0);
}