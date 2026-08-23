/*
Create a struct Student that stores the name and points of a student. Create an array of students and use std::max_element to find the student with the most points, then print that student’s name. std::max_element takes the begin and end of a list, and a function that takes 2 parameters and returns true if the first argument is less than the second.
Given the following array

std::array<Student, 8> arr{
  { { "Albert", 3 },
    { "Ben", 5 },
    { "Christine", 2 },
    { "Dan", 8 }, // Dan has the most points (8).
    { "Enchilada", 4 },
    { "Francis", 1 },
    { "Greg", 3 },
    { "Hagrid", 5 } }
};
*/

#include <algorithm>
#include <iostream>
#include <string>

using std::string;

struct Student
{
    string name;
    int score;
};

int main()
{
    std::array<Student, 8> arr{
      { { "Albert", 3 },
        { "Ben", 5 },
        { "Christine", 2 },
        { "Dan", 8 }, // Dan has the most points (8).
        { "Enchilada", 4 },
        { "Francis", 1 },
        { "Greg", 3 },
        { "Hagrid", 5 } }
    };

    auto lessThan = [](const Student &a, const Student &b) -> bool { return a.score < b.score ; } ;

    const Student* const bestStudent = 
            std::max_element(arr.begin(),
            arr.end(),
            //[](const Student &a, const Student &b) { return a.score < b.score ; });
            lessThan);

    std::cout << bestStudent->name
              << " is the best student. His score is "
              << bestStudent->score << std::endl;

    std::sort(arr.begin(), arr.end(),
            //[](const Student &a, const Student &b) { return a.score < b.score ; });
            lessThan);

    for (auto student : arr)
    {
        std::cout << student.name << ": " << student.score << std::endl;
    }

    return 0;
}

// vim:st=4:ts=4:et:sw=4:
