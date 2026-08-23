#include <thread>

int main()
{
	int num = 10;

	std::pthread thr0 ([&num]()) { num = 0; };
	std::pthread thr1 ([&num]()) { num = 1; };

	thr0.join();
	thr1.join();

	return num;
}
