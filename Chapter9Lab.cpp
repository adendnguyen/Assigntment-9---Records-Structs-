//
// Name: Aden Nguyen
// Date: 06/20/26
// Course: COSC 1437 C++ Programming Fundamentals II
// Desc: Chapter 9 Lab - Student Grade Report System using Records (structs)
//
 
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
 
using namespace std;
 
// Struct definition
struct studentType 
{
    string studentFName;
    string studentLName;
    int testScore;
    char grade;
};
 
// Function prototypes
void readStudentsData(ifstream& inFile, studentType roster[], int size);
void assignGrades(studentType roster[], int size);
int findHighestScore(const studentType roster[], int size);
void printHighestScorers(ostream& out, const studentType roster[], int size, int highestScore);
void printGradeReport(ostream& out, const studentType roster[], int size);
 
int main() 
{
    const int CLASS_SIZE = 20;
    studentType studentRoster[CLASS_SIZE];
    
    // File stream declarations
    ifstream inFile;
    ofstream outFile;
    string inFileName, outFileName;
    
    // TODO: Prompt for input file, check for success.
    cout << "Input File Name: ";
    cin >> inFileName;
    inFile.open(inFileName);
     if(!inFile.is_open())
    {
        cout << ("Error: Input file could not be opened") << endl;
        return 1;
    }
    
    // TODO: Prompt for output file, check for success.
    cout << "Output File Name: ";
    cin >> outFileName;
    outFile.open(outFileName);
     if(!outFile.is_open())
    {
        cout << ("Error: Output file could not be opened") << endl;
        return 1;
    }
    // TODO: Call structural processing functions.
    readStudentsData(inFile, studentRoster, CLASS_SIZE);
    assignGrades(studentRoster,CLASS_SIZE);
    int highestScore = findHighestScore(studentRoster,CLASS_SIZE);
    printGradeReport(outFile,studentRoster,CLASS_SIZE);
    printHighestScorers(outFile, studentRoster, CLASS_SIZE, highestScore);
    // TODO: Close files.
    inFile.close();
    outFile.close();

    return 0;
    
}
 
// TODO: Implement readStudentsData
void readStudentsData(ifstream& inFile, studentType roster[], int size)
{
    for(int i =0; i < size;i++)
    {
         inFile >> roster[i].studentFName >> roster[i].studentLName >> roster[i].testScore;
    }
   
}
// TODO: Implement assignGrades
void assignGrades(studentType roster[], int size)
{
    for(int i = 0; i< size;i++)
    {
        int score = roster[i].testScore;

        if(score >=90)
            roster[i].grade = 'A';
        else if(score >=80)
            roster[i].grade = 'B';
        else if(score >=70)
            roster[i].grade = 'C';
        else if(score >=60)
            roster[i].grade = 'D';
        else 
            roster[i].grade = 'F';
        
    }
}
// TODO: Implement findHighestScore
int findHighestScore(const studentType roster[], int size)
{
    int highestScore = roster[0].testScore;
    for(int i =0; i< size; i++)
    {
        if(roster[i].testScore > highestScore)
            highestScore = roster[i].testScore;
    }
    return highestScore;
}
// TODO: Implement printHighestScorers
void printHighestScorers(ostream& out, const studentType roster[], int size, int highestScore)
{
    out << "Highest Test Score: " << highestScore << endl;
    out << endl;
    out << "Students with the Highest Score: " << endl;


    for(int i = 0; i < size; i++)
    {
        if(roster[i].testScore == highestScore)
        {
            out <<"- " << roster[i].studentLName << ", " << roster[i].studentFName << endl;
        }
    }
}
// TODO: Implement printGradeReport
void printGradeReport(ostream& out, const studentType roster[], int size)
{
    
    out << "---------------------------------------------" <<endl;
    out << setw(35)<<   " ANNUAL CLASS GRADE REPORT" << endl;
    out << "---------------------------------------------" <<endl;
    out << left << setw(27) << "Student Name" << right << setw(10) << "Test Score" << setw(8) << "Grade" << endl;
    out << "---------------------------------------------" <<endl;
    for(int i =0; i < size;i++)
    {
        string name = roster[i].studentLName + " " + roster[i].studentFName;
        out << left << setw(27) << name << right << setw(6) << roster[i].testScore << right << setw(10) << roster[i].grade << endl;

    }
    out << "---------------------------------------------" <<endl;
    out << endl;
}