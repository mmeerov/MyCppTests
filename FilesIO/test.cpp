#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <string>

/* Read lines from file and write to another file
   only lines that are not numbers
   If a line includes ':', print stings in separate lines
*/

using namespace std;

const string INFILE("infile.txt");
const string OUTFILE("outfile.txt");

static bool IsNumber(const string s)
{
    if (s[0] == '-')
        return all_of(s.begin() + 1, s.end(), ::isdigit);
    else
        return all_of(s.begin(), s.end(), ::isdigit);
}


int main()
{
    ifstream inFile(INFILE);
    ofstream outFile(OUTFILE);

    string line, str;
    while (inFile)
    {
        getline(inFile, line);

        if (inFile && ! IsNumber(line))
        {
            cout << "line=[" << line << "]" << endl;
            stringstream strStr(line);
            while (getline(strStr, str, ':'))
            {
                cout << "\tstr=[" << str << "]" << endl;
                outFile <<  str << endl;
            }
        }
    }

    inFile.close();
    outFile.close();
    //
    string x = "10";
    int y = 20;
    string z = x + to_string(y);
    cout << "z=" << z << endl;

    return 0;
}

// vim:ts=4:sw=4:et:
