// M2. Managing Memory Programming Project.cpp
// Programmer: Sean Greene
// Date: 3/3/2026
// Program:Course Grades Program
// Requirements:
// Read the number of students and number of tests from the first line of the input file.
// Dynamically allocate an array of student structs based on the number of students.
// Inside each struct, dynamically allocate an array to store that student’s test scores.
// Calculate each student’s average, assign a letter grade, and output a formatted grade report.
// Deallocate all dynamic memory in the correct order before the program terminates.

#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

struct Student
{
    string lastname;
    int studentid;
    int* testscores;
    double average;
    char lettergrade;
};

void Readdata(ifstream& infile, Student*& students, int& numstudents, int& numtests);
void Calculateaverages(Student* students, int numstudents, int numtests);
void Assigngrades(Student* students, int numstudents);
void Printreport(const Student* students, int numstudents);
void Deallocatememory(Student* students, int numstudents);

int main()
{
    ifstream infile("student_data.txt");

    if (!infile)
    {
        cout << "Error opening file." << endl;
        return 1;
    }

    Student* students = nullptr;
    int numstudents = 0;
    int numtests = 0;

    Readdata(infile, students, numstudents, numtests);
    Calculateaverages(students, numstudents, numtests);
    Assigngrades(students, numstudents);
    Printreport(students, numstudents);
    Deallocatememory(students, numstudents);

    infile.close();

    return 0;
}

void Readdata(ifstream& infile, Student*& students, int& numstudents, int& numtests)
{
    infile >> numstudents >> numtests;

    students = new Student[numstudents];

    for (int i = 0; i < numstudents; i++)
    {
        infile >> students[i].lastname;
        infile >> students[i].studentid;

        students[i].testscores = new int[numtests];

        for (int j = 0; j < numtests; j++)
        {
            infile >> students[i].testscores[j];
        }
    }
}

void Calculateaverages(Student* students, int numstudents, int numtests)
{
    for (int i = 0; i < numstudents; i++)
    {
        int sum = 0;

        for (int j = 0; j < numtests; j++)
        {
            sum += students[i].testscores[j];
        }

        students[i].average = static_cast<double>(sum) / numtests;
    }
}

void Assigngrades(Student* students, int numstudents)
{
    for (int i = 0; i < numstudents; i++)
    {
        if (students[i].average >= 90)
            students[i].lettergrade = 'A';
        else if (students[i].average >= 80)
            students[i].lettergrade = 'B';
        else if (students[i].average >= 70)
            students[i].lettergrade = 'C';
        else if (students[i].average >= 60)
            students[i].lettergrade = 'D';
        else
            students[i].lettergrade = 'F';
    }
}

void Printreport(const Student* students, int numstudents)
{
    cout << fixed << setprecision(1);

    cout << "\nCourse grade report\n";
    cout << "--------------------------------------------\n";
    cout << left << setw(12) << "Name"
        << setw(10) << "Id"
        << setw(10) << "Average"
        << setw(6) << "Grade" << endl;
    cout << "--------------------------------------------\n";

    for (int i = 0; i < numstudents; i++)
    {
        cout << left << setw(12) << students[i].lastname
            << setw(10) << students[i].studentid
            << setw(10) << students[i].average
            << setw(6) << students[i].lettergrade << endl;
    }

    cout << "--------------------------------------------\n";
}

void Deallocatememory(Student* students, int numstudents)
{
    for (int i = 0; i < numstudents; i++)
    {
        delete[] students[i].testscores;
    }

    delete[] students;
}