#include <iostream>
#include <string>

int main()
{
	using namespace std;

	string res("TIME(2024-0808_12:10:05)");

	if (res.compare(0, sizeof("TIME(") - 1, "TIME(") == 0)
	//if (res.compare(0, 5, "TIME(") == 0)
		cout << "Found\n";
	else
		cout << "Not found\n";

	cout << "sizeof is " << sizeof("TIME(") << "\n";


	const char KEY_SEPARATOR = ';';
	const string LookupKey{"123;EMPTY;5;55;78;"};

	const string key = "EMPTY";

	bool found = false;
	size_t posCurr = 0;
	size_t posPrev = 0;
	while ( !found )
	{
		(posCurr == 0) ? posPrev = posCurr : posPrev = posCurr + 1;
		posCurr = LookupKey.find_first_of(KEY_SEPARATOR, posPrev);

		cout << posPrev << ":" << posCurr << endl;

		if (posCurr == string::npos)
			break;

		if ((posCurr - posPrev) != key.length())
			continue;

		if (LookupKey.compare(posPrev, key.length(), key) == 0)
		{
			found = true;
			break;
		}
	}

	(found) ? cout << "Found 1\n" : cout << "NOT found 1\n";

	string str = LookupKey;
	str += key + ";";
	cout << str << endl;

	return 0;
}
