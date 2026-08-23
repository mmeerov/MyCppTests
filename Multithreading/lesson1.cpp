#include <thread>
#include <chrono>
#include <iostream>
#include <stdio.h>

typedef unsigned long long ull;

using std::cout;
using std::endl;

const ull MAX_NUM = 9223372036854775806;

static ull getSum(ull startNum, ull endNum)
{
    ull sum = startNum, i;

    for (i=startNum +2; i < endNum && sum < MAX_NUM; i=i+2)
    {
        sum += i;
    }
    cout << "max num is " << i << ", ";
    cout << "sum is " << sum << endl;

    return sum;
}

int main()
{
    using namespace std::chrono;

    high_resolution_clock::time_point startTime = high_resolution_clock::now();

    std::thread t1(getSum, 2, 6074001002);
    std::thread t2(getSum, 1, 6074001001);
    t1.join();
    t2.join();

    high_resolution_clock::time_point endTime = high_resolution_clock::now();

    duration<double> timePeriod = duration_cast< duration<double> >(endTime - startTime);
    cout << "Time period is " << timePeriod.count() << " seconds" << endl;

    microseconds timePeriodMs = duration_cast< microseconds >(endTime - startTime);
    cout << "Time period is " << timePeriodMs.count() << " microseconds" << endl;

    milliseconds ms = duration_cast<milliseconds>(endTime - startTime);
    printf("printf: Time period is %s ms\n", std::to_string(ms.count()).c_str());

    return 0;
}
