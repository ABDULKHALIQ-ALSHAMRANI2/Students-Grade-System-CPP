#include <iostream>
#include <string>

using namespace std;

// ANSI Escape Codes for console text coloring and formatting
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string BLUE = "\033[34m";
const string MAGENTA = "\033[35m";
const string CYAN = "\033[36m";
const string WHITE = "\033[37m";
const string BOLD = "\033[1m";
const string UNDERLINE = "\033[4m";
const string RESET = "\033[0m";


const string CLEAR_SCREEN = "\033[2J\033[1;1H";

// Draws a visual separator line in the console
void Pattern(const string& pattern)
{
    for (int i = 0; i < 35; i++)
    {
        cout << CYAN << pattern << RESET;
    }
    cout << endl;
}

// Prints a styled and highlighted message framed by patterns
void PrintMessage(const string& message, const string& pattern = "-")
{
    Pattern(pattern);
    cout << YELLOW << BOLD << message << RESET << endl;
    Pattern(pattern);
}

// Prompts user for the number of students with input validation (Range: 1-30)
int GetStudentsCount()
{
    int student;
    PrintMessage("How many students? ");
    while (!(cin >> student) || student < 1 || student > 30)
    {
        cout << RED << BOLD << "❌ Invalid input!\nPlease enter a number between 1 and 30: " << RESET << endl;
        cin.clear();            // Clear the error flag on cin
        cin.ignore(1000, '\n'); // Discard invalid characters from buffer
    }
    return student;
}

// Prompts user for the number of subjects with input validation (Range: 1-10)
int GetSubjectsCount()
{
    int subjects;
    PrintMessage("How many subjects per student?");
    while (!(cin >> subjects) || subjects < 1 || subjects > 10)
    {
        cout << RED << BOLD << "❌ Invalid input!\nPlease enter a number between 1 and 10: " << RESET << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return subjects;
}

// Safely reads the student's name, supporting full names with spaces
string GetStudentName()
{
    string name;
    PrintMessage("Please Enter Student Name:");
    getline(cin >> ws, name); // 'ws' discards any leading whitespaces/newlines
    return name;
}

// Prompts for and validates the subject grade (Range: 0-100)
double GetGrade()
{
    double grade;
    PrintMessage("Please Enter Grade:");
    while (!(cin >> grade) || grade < 0 || grade > 100)
    {
        cout << RED << "Invalid! Please enter grade between 0 and 100: " << RESET;
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return grade;
}

// Evaluates and displays whether the student passed or failed based on the average
void PrintStatus(double average)
{
    if (average >= 50)
    {
        PrintMessage("Status: PASSED", "=");
    }
    else
    {
        PrintMessage("Status: FAILED", "=");
    }
}

int main()
{
    bool bIsChek = false;

    do
    {
        
        cout << CLEAR_SCREEN;

        PrintMessage("Welcome to Students Grade System", "=");

        // Get validated counts for students and subjects
        int numStudents = GetStudentsCount();
        int numSubjects = GetSubjectsCount();

        // Main processing loop for each student
        for (int i = 0; i < numStudents; i++)
        {
            string mNameStudent = GetStudentName();
            double nTotal = 0;

            // Nested loop to collect grades for all subjects
            for (int k = 0; k < numSubjects; k++)
            {
                cout << BOLD << "\nSubject #" << (k + 1) << RESET << endl;
                double grade = GetGrade();
                nTotal += grade;
            }

            // Calculate performance metrics
            double average = nTotal / numSubjects;

            // Display final report for the student
            cout << UNDERLINE << "\n--- Results for: " << mNameStudent << " ---" << RESET << endl;
            cout << "Total: " << nTotal << "\tAverage: " << average << "%" << endl;
            PrintStatus(average);
            cout << "******************************" << endl;
        }

        int nContinue = 0; 
        bIsChek = false;

        PrintMessage("If you wish to continue, press the number 1\nor any key on the keyboard to exit.");

        cin >> nContinue;

        if (nContinue == 1)
        {
            bIsChek = true;
        }
        else
        {
            
            cin.clear();
            cin.ignore(1000, '\n');
        }

    } while (bIsChek);

    cout << YELLOW << BOLD << endl; 
    cout << "╔══════════════════════════════════════════════════╗" << endl;
    cout << "║    Thank you for using our app! C#Fazza++ 😏     ║" << endl;
    cout << "╚══════════════════════════════════════════════════╝" << RESET << endl;
    return 0;
}