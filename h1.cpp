#include "splashkit.h"

using namespace std;

const int MAX_STUDENTS = 100;

// ======================================================
// STRUCT
// ======================================================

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

// ======================================================
// GLOBAL VARIABLES
// ======================================================

student_data students[MAX_STUDENTS];

int student_count = 0;

// INPUT BOXES

string input_name = "";
string input_id = "";
string input_mark1 = "";
string input_mark2 = "";
string input_mark3 = "";

int active_box = 0;

// SCREEN STATES

enum screen_mode
{
    HOME_SCREEN,
    VIEW_SCREEN,
    RANK_SCREEN
};

screen_mode current_screen = HOME_SCREEN;

// ======================================================
// FUNCTION DECLARATIONS
// ======================================================

void draw_button(
    string text,
    int x,
    int y,
    int w,
    int h,
    color clr
);

bool button_clicked(
    int x,
    int y,
    int w,
    int h
);

void draw_input_box(
    string label,
    string value,
    int x,
    int y,
    bool active
);

void handle_text_input();

void add_student();

void draw_home_screen();

void draw_view_screen();

void draw_rank_screen();

int calculate_total(student_data s);

double calculate_average(int total);

string calculate_grade(double average);

// ======================================================
// MAIN
// ======================================================

int main()
{
    open_window(
        "Student Performance Manager",
        1400,
        850
    );

    while(!window_close_requested("Student Performance Manager"))
    {
        process_events();

        clear_screen(COLOR_WHITE);

        // ==================================================
        // HOME SCREEN
        // ==================================================

        if(current_screen == HOME_SCREEN)
        {
            draw_home_screen();

            handle_text_input();

            if(mouse_clicked(LEFT_BUTTON))
            {
                // INPUT BOXES

                if(button_clicked(350, 150, 350, 50))
                {
                    active_box = 1;
                }

                else if(button_clicked(350, 240, 350, 50))
                {
                    active_box = 2;
                }

                else if(button_clicked(350, 330, 350, 50))
                {
                    active_box = 3;
                }

                else if(button_clicked(350, 420, 350, 50))
                {
                    active_box = 4;
                }

                else if(button_clicked(350, 510, 350, 50))
                {
                    active_box = 5;
                }

                // BUTTONS

                else if(button_clicked(150, 650, 250, 70))
                {
                    add_student();
                }

                else if(button_clicked(500, 650, 250, 70))
                {
                    current_screen = VIEW_SCREEN;
                }

                else if(button_clicked(850, 650, 250, 70))
                {
                    current_screen = RANK_SCREEN;
                }
            }
        }

        // ==================================================
        // VIEW SCREEN
        // ==================================================

        else if(current_screen == VIEW_SCREEN)
        {
            draw_view_screen();

            if(mouse_clicked(LEFT_BUTTON))
            {
                if(button_clicked(40, 40, 180, 60))
                {
                    current_screen = HOME_SCREEN;
                }
            }
        }

        // ==================================================
        // RANK SCREEN
        // ==================================================

        else if(current_screen == RANK_SCREEN)
        {
            draw_rank_screen();

            if(mouse_clicked(LEFT_BUTTON))
            {
                if(button_clicked(40, 40, 180, 60))
                {
                    current_screen = HOME_SCREEN;
                }
            }
        }

        refresh_screen(60);
    }

    return 0;
}

// ======================================================
// DRAW HOME SCREEN
// ======================================================

void draw_home_screen()
{
    draw_text(
        "STUDENT PERFORMANCE MANAGER",
        COLOR_BLACK,
        "arial",
        36,
        360,
        30
    );

    draw_text(
        "Add Student Information",
        COLOR_DARK_BLUE,
        "arial",
        28,
        470,
        90
    );

    draw_input_box(
        "Name",
        input_name,
        120,
        150,
        active_box == 1
    );

    draw_input_box(
        "Student ID",
        input_id,
        120,
        240,
        active_box == 2
    );

    draw_input_box(
        "Mark 1",
        input_mark1,
        120,
        330,
        active_box == 3
    );

    draw_input_box(
        "Mark 2",
        input_mark2,
        120,
        420,
        active_box == 4
    );

    draw_input_box(
        "Mark 3",
        input_mark3,
        120,
        510,
        active_box == 5
    );

    draw_button(
        "ADD STUDENT",
        150,
        650,
        250,
        70,
        COLOR_GREEN
    );

    draw_button(
        "VIEW STUDENTS",
        500,
        650,
        250,
        70,
        COLOR_BLUE
    );

    draw_button(
        "RANK STUDENTS",
        850,
        650,
        250,
        70,
        COLOR_ORANGE
    );
}

// ======================================================
// DRAW VIEW SCREEN
// ======================================================

void draw_view_screen()
{
    draw_text(
        "STUDENT RECORDS",
        COLOR_BLACK,
        "arial",
        34,
        500,
        20
    );

    draw_button(
        "BACK",
        40,
        40,
        180,
        60,
        COLOR_RED
    );

    int y = 140;

    for(int i = 0; i < student_count; i++)
    {
        fill_rectangle(
            COLOR_LIGHT_BLUE,
            100,
            y,
            1100,
            90
        );

        draw_rectangle(
            COLOR_BLACK,
            100,
            y,
            1100,
            90
        );

        draw_text(
            "Name: " + students[i].name,
            COLOR_BLACK,
            "arial",
            20,
            130,
            y + 15
        );

        draw_text(
            "ID: " + students[i].student_id,
            COLOR_BLACK,
            "arial",
            20,
            130,
            y + 50
        );

        draw_text(
            "Average: " +
            std::to_string(students[i].average),
            COLOR_BLACK,
            "arial",
            20,
            550,
            y + 15
        );

        draw_text(
            "Grade: " + students[i].grade,
            COLOR_BLACK,
            "arial",
            20,
            550,
            y + 50
        );

        y += 120;
    }
}

// ======================================================
// DRAW RANK SCREEN
// ======================================================

void draw_rank_screen()
{
    // BUBBLE SORT

    student_data temp;

    for(int i = 0; i < student_count - 1; i++)
    {
        for(int j = 0; j < student_count - i - 1; j++)
        {
            if(students[j].average <
               students[j + 1].average)
            {
                temp = students[j];

                students[j] = students[j + 1];

                students[j + 1] = temp;
            }
        }
    }

    draw_text(
        "STUDENT RANKINGS",
        COLOR_BLACK,
        "arial",
        34,
        500,
        20
    );

    draw_button(
        "BACK",
        40,
        40,
        180,
        60,
        COLOR_RED
    );

    int y = 140;

    for(int i = 0; i < student_count; i++)
    {
        fill_rectangle(
            COLOR_YELLOW,
            150,
            y,
            1000,
            90
        );

        draw_rectangle(
            COLOR_BLACK,
            150,
            y,
            1000,
            90
        );

        draw_text(
            "Rank: " +
            std::to_string(i + 1),
            COLOR_BLACK,
            "arial",
            22,
            180,
            y + 15
        );

        draw_text(
            "Name: " + students[i].name,
            COLOR_BLACK,
            "arial",
            20,
            180,
            y + 50
        );

        draw_text(
            "Average: " +
            std::to_string(students[i].average),
            COLOR_BLACK,
            "arial",
            20,
            550,
            y + 50
        );

        draw_text(
            "Grade: " + students[i].grade,
            COLOR_BLACK,
            "arial",
            20,
            850,
            y + 50
        );

        y += 120;
    }
}

// ======================================================
// HANDLE TEXT INPUT
// ======================================================

void handle_text_input()
{
    if(key_typed(BACKSPACE_KEY))
    {
        if(active_box == 1 &&
           input_name.length() > 0)
        {
            input_name.pop_back();
        }

        else if(active_box == 2 &&
                input_id.length() > 0)
        {
            input_id.pop_back();
        }

        else if(active_box == 3 &&
                input_mark1.length() > 0)
        {
            input_mark1.pop_back();
        }

        else if(active_box == 4 &&
                input_mark2.length() > 0)
        {
            input_mark2.pop_back();
        }

        else if(active_box == 5 &&
                input_mark3.length() > 0)
        {
            input_mark3.pop_back();
        }
    }

    string typed = text_input();

    if(typed.length() > 0)
    {
        if(active_box == 1)
        {
            input_name += typed;
        }

        else if(active_box == 2)
        {
            input_id += typed;
        }

        else if(active_box == 3)
        {
            input_mark1 += typed;
        }

        else if(active_box == 4)
        {
            input_mark2 += typed;
        }

        else if(active_box == 5)
        {
            input_mark3 += typed;
        }
    }
}

// ======================================================
// DRAW BUTTON
// ======================================================

void draw_button(
    string text,
    int x,
    int y,
    int w,
    int h,
    color clr
)
{
    fill_rectangle(clr, x, y, w, h);

    draw_rectangle(COLOR_BLACK, x, y, w, h);

    draw_text(
        text,
        COLOR_WHITE,
        "arial",
        22,
        x + 30,
        y + 22
    );
}

// ======================================================
// BUTTON CLICK
// ======================================================

bool button_clicked(
    int x,
    int y,
    int w,
    int h
)
{
    return mouse_x() > x &&
           mouse_x() < x + w &&
           mouse_y() > y &&
           mouse_y() < y + h;
}

// ======================================================
// DRAW INPUT BOX
// ======================================================

void draw_input_box(
    string label,
    string value,
    int x,
    int y,
    bool active
)
{
    draw_text(
        label + ":",
        COLOR_BLACK,
        "arial",
        24,
        x,
        y + 10
    );

    if(active)
    {
        fill_rectangle(
            COLOR_YELLOW,
            x + 230,
            y,
            350,
            50
        );
    }
    else
    {
        fill_rectangle(
            COLOR_LIGHT_GRAY,
            x + 230,
            y,
            350,
            50
        );
    }

    draw_rectangle(
        COLOR_BLACK,
        x + 230,
        y,
        350,
        50
    );

    draw_text(
        value,
        COLOR_BLACK,
        "arial",
        20,
        x + 240,
        y + 15
    );
}

// ======================================================
// ADD STUDENT
// ======================================================

void add_student()
{
    if(input_name == "" ||
       input_id == "" ||
       input_mark1 == "" ||
       input_mark2 == "" ||
       input_mark3 == "")
    {
        return;
    }

    student_data s;

    s.name = input_name;

    s.student_id = input_id;

    s.mark1 = stoi(input_mark1);

    s.mark2 = stoi(input_mark2);

    s.mark3 = stoi(input_mark3);

    s.total = calculate_total(s);

    s.average = calculate_average(s.total);

    s.grade = calculate_grade(s.average);

    students[student_count] = s;

    student_count++;

    // CLEAR INPUTS

    input_name = "";

    input_id = "";

    input_mark1 = "";

    input_mark2 = "";

    input_mark3 = "";
}

// ======================================================
// CALCULATE TOTAL
// ======================================================

int calculate_total(student_data s)
{
    return s.mark1 +
           s.mark2 +
           s.mark3;
}

// ======================================================
// CALCULATE AVERAGE
// ======================================================

double calculate_average(int total)
{
    return total / 3.0;
}

// ======================================================
// CALCULATE GRADE
// ======================================================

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