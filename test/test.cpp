#include <iostream>
#include <vector>
#include <algorithm>
#include <unistd.h>
#include <string.h>
#include <exception>
#include <stdarg.h>

/* Simple lambdas
 * Null pointers
 * auto type
 * Accessing empty vector
 * Stack unwinding uppon exception
 */

using std::cout;

static void ThrowException()
{
	throw std::runtime_error (std::string("ThrowException()!"));
}

static void ThrowNestedException()
{
	ThrowException();
}

static void TestPointer(int const * const p)
{
	//if (p == nullptr)
	/*
	if (p == 0)
		cout << "NULL\n";
	else
		cout << "NOT NULL\n";
	*/
	if (p) cout << "NOT ";
        cout << "NULL\n";
}

const int MAXlogicalNAME = 32;

static bool FindStrInCmdline(const char **cmdlineArr, const char* ln)
{
	if (strlen(ln) == 0)
		return false;

	size_t i=0;
	const char *subStr = "-ln";

	while (cmdlineArr[i] != NULL) {
		printf("cmdlineArr[%lu] = [%s]\n", i, cmdlineArr[i]);
		if (!strcmp(cmdlineArr[i], ln) && !strcmp(cmdlineArr[i-1], subStr)) {
			return true;
		}
		++i;
	}

	return false;
}

static void WriteFormatted ( const char * format, ... )
{
  va_list args;
  va_start (args, format);
  vprintf (format, args);
  va_end (args);
}

// ====== Main =====
int main(void)
{
	int *pTest = new (int);

	auto lambdaFunc = [] (const int* const p) {
		cout << "lambda: ";
		if (p) cout << "NOT ";
		cout << "NULL\n";
	};

	TestPointer(pTest);
	lambdaFunc(pTest);

	delete pTest;

	TestPointer(pTest);

	// pTest = 0;
	pTest = nullptr;

	TestPointer(pTest);

	std::vector<int> iVec = { 1, 2, 3, 4, 5 };

	for (auto i : iVec) {
		cout << i << " ";
	}
	cout << std::endl;

	std::for_each (iVec.cbegin(), iVec.cend(), [](int i){ cout << i << "_"; } ) ;
	cout << std::endl;

	char hostName[256];
	gethostname(hostName, sizeof(hostName));
	hostName[sizeof(hostName) - 1] = '\0';
	cout << "hostname=[" << hostName << "] length=" << strlen(hostName) << "\n";

	std::vector<int> iVec1;
	if (iVec1.size())
	{
		std::vector<int>::const_iterator it = iVec1.begin();
		cout << (*it) << "\n";
	}
	// else - segmentation fault occurs if empty vector is accessed (no exception thrown)

	try
	{
		ThrowNestedException();
	}
	catch (std::exception &ex)
	{
		cout << "Caught exception: " << ex.what() << "\n";
	}

	std::string tmpStr;
	(tmpStr.c_str() == NULL) ? cout << "NULL\n" : cout << "not NULL\n" ;

	cout << "tmpStr=[" << tmpStr << "]\n" ;
	printf("tmpStr=[%s]\n", tmpStr.c_str());

	//const char *cmdlineArr[] = {"-ln GSM-1", "-node C7", "-sf UTU_setup-GSM.conf", "-NO_CHK_UI", "-NOCLEANUP", "-ttopt 0x01", "-start", NULL };
	const char *cmdlineArr[] = {"-ln", "GSM-1", "-node", "C7", "-sf", "UTU_setup-GSM.conf", "-NO_CHK_UI", "-NOCLEANUP", "-ttopt", "0x01", "-start", NULL };

	const char *logicalName = "GSM-1";
	if (FindStrInCmdline(cmdlineArr, logicalName))
		printf ("Found [%s]\n", logicalName);
	else
		printf ("NOT Found [%s]\n", logicalName);

	const char *url = "error: Cannot access memory at address 0x4f50604da6a6df06";
	WriteFormatted("url=[%s]\n", url);

	return 0;

}

