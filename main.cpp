#include "splashkit.h"

using namespace std;

const int MAX_STUDENTS = 100;

// Structure to store student information
struct student_data
{
    string name;
    string student_id;

    int mark1;
    int mark2;
    int mark3;

    int total;
    double average;
    string grade;
};

// Function prototypes
void show_menu();

int read_integer(string prompt);

void add_student(student_data students[], int &count);

void view_students(student_data students[], int count);

void search_student(student_data students[], int count);

void update_student(student_data students[], int count);

void delete_student(student_data students[], int &count);

void rank_students(student_data students[], int count);

int calculate_total(student_data s);

double calculate_average(int total);

string calculate_grade(double average);

int main()
{
    student_data students[MAX_STUDENTS];

    int student_count = 0;
    int option;

    do
    {
        show_menu();

        option = read_integer("Enter option: ");

        switch(option)
        {
            case 1:
                add_student(students, student_count);
                break;

            case 2:
                view_students(students, student_count);
                break;

            case 3:
                search_student(students, student_count);
                break;

            case 4:
                update_student(students, student_count);
                break;

            case 5:
                delete_student(students, student_count);
                break;

            case 6:
                rank_students(students, student_count);
                break;

            case 7:
                write_line("Exiting program...");
                break;

            default:
                write_line("Invalid option");
        }

    } while(option != 7);

    return 0;
}

// Function to display menu
void show_menu()
{
    write_line("");
    write_line("==================================");
    write_line(" Student Performance Manager ");
    write_line("==================================");

    write_line("1. Add Student");
    write_line("2. View Students");
    write_line("3. Search Student");
    write_line("4. Update Student");
    write_line("5. Delete Student");
    write_line("6. Rank Students");
    write_line("7. Exit");

    write_line("==================================");
}

// Function to read integer input
int read_integer(string prompt)
{
    string line;

    write(prompt);

    line = read_line();

    return stoi(line);
}

// Function to calculate total marks
int calculate_total(student_data s)
{
    return s.mark1 + s.mark2 + s.mark3;
}

// Function to calculate average marks
double calculate_average(int total)
{
    return total / 3.0;
}

// Function to assign grades
string calculate_grade(double average)
{
    if(average >= 80)
    {
        return "HD";
    }
    else if(average >= 70)
    {
        return "D";
    }
    else if(average >= 60)
    {
        return "C";
    }
    else if(average >= 50)
    {
        return "P";
    }
    else
    {
        return "F";
    }
}

// Function to add student
void add_student(student_data students[], int &count)
{
    student_data s;

    write("Enter student name: ");
    s.name = read_line();

    write("Enter student ID: ");
    s.student_id = read_line();

    s.mark1 = read_integer("Enter mark 1: ");
    s.mark2 = read_integer("Enter mark 2: ");
    s.mark3 = read_integer("Enter mark 3: ");

    s.total = calculate_total(s);

    s.average = calculate_average(s.total);

    s.grade = calculate_grade(s.average);

    students[count] = s;

    count++;

    write_line("");
    write_line("Student added successfully!");
}

// Function to display all students
void view_students(student_data students[], int count)
{
    if(count == 0)
    {
        write_line("");
        write_line("No student records found.");
        return;
    }

    for(int i = 0; i < count; i++)
    {
        write_line("");
        write_line("============= Student Record =============");

        write_line("Name: " + students[i].name);

        write_line("Student ID: " + students[i].student_id);

        write_line("Mark 1: " + std::to_string(students[i].mark1));

        write_line("Mark 2: " + std::to_string(students[i].mark2));

        write_line("Mark 3: " + std::to_string(students[i].mark3));

        write_line("Total: " + std::to_string(students[i].total));

        write_line("Average: " + std::to_string(students[i].average));

        write_line("Grade: " + students[i].grade);
    }
}

// Function to search student
void search_student(student_data students[], int count)
{
    string search_name;

    bool found = false;

    write("Enter student name to search: ");

    search_name = read_line();

    for(int i = 0; i < count; i++)
    {
        if(students[i].name == search_name)
        {
            write_line("");
            write_line("Student Found");
            write_line("--------------------------------");

            write_line("Name: " + students[i].name);

            write_line("Student ID: " + students[i].student_id);

            write_line("Average: " + std::to_string(students[i].average));

            write_line("Grade: " + students[i].grade);

            found = true;
        }
    }

    if(found == false)
    {
        write_line("Student not found.");
    }
}

// Function to update student
void update_student(student_data students[], int count)
{
    string search_name;

    bool found = false;

    write("Enter student name to update: ");

    search_name = read_line();

    for(int i = 0; i < count; i++)
    {
        if(students[i].name == search_name)
        {
            found = true;

            write_line("");
            write_line("Student Found");
            write_line("----------------------------");

            students[i].mark1 = read_integer("Enter new mark 1: ");

            students[i].mark2 = read_integer("Enter new mark 2: ");

            students[i].mark3 = read_integer("Enter new mark 3: ");

            students[i].total = calculate_total(students[i]);

            students[i].average = calculate_average(students[i].total);

            students[i].grade = calculate_grade(students[i].average);

            write_line("Student updated successfully!");
        }
    }

    if(found == false)
    {
        write_line("Student not found.");
    }
}

// Function to delete student
void delete_student(student_data students[], int &count)
{
    string search_name;

    bool found = false;

    write("Enter student name to delete: ");

    search_name = read_line();

    for(int i = 0; i < count; i++)
    {
        if(students[i].name == search_name)
        {
            found = true;

            for(int j = i; j < count - 1; j++)
            {
                students[j] = students[j + 1];
            }

            count--;

            write_line("Student deleted successfully!");

            break;
        }
    }

    if(found == false)
    {
        write_line("Student not found.");
    }
}

// Function to rank students
void rank_students(student_data students[], int count)
{
    student_data temp;

    // Sort students based on average marks
    for(int i = 0; i < count - 1; i++)
    {
        for(int j = 0; j < count - i - 1; j++)
        {
            if(students[j].average < students[j + 1].average)
            {
                temp = students[j];

                students[j] = students[j + 1];

                students[j + 1] = temp;
            }
        }
    }

    write_line("");
    write_line("============= Student Rankings =============");

    for(int i = 0; i < count; i++)
    {
        write_line("");

        write_line("Rank: " + std::to_string(i + 1));

        write_line("Name: " + students[i].name);

        write_line("Student ID: " + students[i].student_id);

        write_line("Average: " + std::to_string(students[i].average));

        write_line("Grade: " + students[i].grade);

        write_line("--------------------------------------------");
    }
}