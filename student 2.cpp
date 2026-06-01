#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Student
{
public:
    string roll;
    string name;
    string age;
};

void displayStudents()
{
    ifstream file("student.txt");
    string line;

    cout << "\nStudent Records:\n";

    while(getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

void searchStudent()
{
    string roll;
    string line;
    bool found = false;

    cout << "Enter Roll Number: ";
    cin >> roll;

    ifstream file("student.txt");

    while(getline(file, line))
    {
        if(line.find(roll) != string::npos)
        {
            cout << "Student Found:\n";
            cout << line << endl;
            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "Student not found\n";
    }

    file.close();
}

void updateStudent()
{
    string roll;
    string line;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    string newName;
    string newAge;

    cout << "Enter New Name: ";
    cin >> newName;

    cout << "Enter New Age: ";
    cin >> newAge;

    ifstream file("student.txt");
    ofstream temp("temp.txt");

    while(getline(file, line))
    {
        if(line.find(roll) != string::npos)
        {
            temp << roll << ","
                 << newName << ","
                 << newAge << endl;
        }
        else
        {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    remove("student.txt");
    rename("temp.txt", "student.txt");

    cout << "Record Updated Successfully\n";
}

void deleteStudent()
{
    string roll;
    string line;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("student.txt");
    ofstream temp("temp.txt");

    while(getline(file, line))
    {
        if(line.find(roll) == string::npos)
        {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    remove("student.txt");
    rename("temp.txt", "student.txt");

    cout << "Record Deleted Successfully\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== STUDENT SYSTEM =====\n";
        cout << "1. Display All Students\n";
        cout << "2. Search Student\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                displayStudents();
                break;

            case 2:
                searchStudent();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                cout << "Goodbye\n";
                break;

            default:
                cout << "Invalid Choice\n";
        }

    } while(choice != 5);

    return 0;
}
