from tkinter import *
from tkinter import ttk
from tkinter import messagebox
from tkinter import simpledialog
import json

# =========================================================
# LOGIN SYSTEM
# =========================================================

def login():

    username = simpledialog.askstring(
        "Admin Login",
        "Enter Username:"
    )

    password = simpledialog.askstring(
        "Admin Login",
        "Enter Password:",
        show="*"
    )

    if username == "admin" and password == "1234":

        messagebox.showinfo(
            "Access Granted",
            "Welcome Admin!"
        )

    else:

        messagebox.showerror(
            "Access Denied",
            "Invalid Username or Password"
        )

        exit()

# =========================================================
# WINDOW
# =========================================================

window = Tk()

login()

window.title("Student Performance Manager")

window.geometry("1700x900")

window.config(bg="#E6CFA7")

window.resizable(False, False)

# =========================================================
# STUDENT STORAGE
# =========================================================

students = []

# =========================================================
# LOAD DATA
# =========================================================

def load_data():

    global students

    try:

        with open("students.txt", "r") as file:

            students = json.load(file)

    except:

        students = []

# =========================================================
# SAVE DATA
# =========================================================

def save_data():

    with open("students.txt", "w") as file:

        json.dump(students, file)

# =========================================================
# FUNCTIONS
# =========================================================

def calculate_grade(avg):

    if avg >= 80:
        return "HD"

    elif avg >= 70:
        return "D"

    elif avg >= 60:
        return "C"

    elif avg >= 50:
        return "P"

    else:
        return "F"

# =========================================================
# ADD STUDENT
# =========================================================

def add_student():

    try:

        name = entry_name.get()

        student_id = entry_id.get()

        mark1 = int(entry_mark1.get())

        mark2 = int(entry_mark2.get())

        mark3 = int(entry_mark3.get())

        total = mark1 + mark2 + mark3

        average = total / 3

        grade = calculate_grade(average)

        student = {
            "name": name,
            "id": student_id,
            "mark1": mark1,
            "mark2": mark2,
            "mark3": mark3,
            "average": average,
            "grade": grade
        }

        students.append(student)

        save_data()

        show_students()

        clear_inputs()

        messagebox.showinfo(
            "Success",
            "Student Added Successfully"
        )

    except:

        messagebox.showerror(
            "Error",
            "Please enter valid details"
        )

# =========================================================
# SHOW STUDENTS
# =========================================================

def show_students():

    table.delete(*table.get_children())

    for student in students:

        table.insert(
            "",
            END,
            values=(
                student["name"],
                student["id"],
                student["mark1"],
                student["mark2"],
                student["mark3"],
                round(student["average"], 2),
                student["grade"]
            )
        )

# =========================================================
# CLEAR INPUTS
# =========================================================

def clear_inputs():

    entry_name.delete(0, END)

    entry_id.delete(0, END)

    entry_mark1.delete(0, END)

    entry_mark2.delete(0, END)

    entry_mark3.delete(0, END)

# =========================================================
# DELETE STUDENT
# =========================================================
def delete_student():

    selected = table.selection()

    if not selected:

        messagebox.showerror(
            "Error",
            "Please select a student"
        )

        return

    selected_item = selected[0]

    item = table.item(selected_item)

    student_id = str(item["values"][1])

    # REMOVE FROM LIST

    for student in students[:]:

        if str(student["id"]) == student_id:

            students.remove(student)

    # REMOVE FROM TABLE

    table.delete(selected_item)

    # SAVE UPDATED DATA

    save_data()

    messagebox.showinfo(
        "Deleted",
        "Student Deleted Successfully"
    )

# =========================================================
# SEARCH STUDENT
# =========================================================

def search_student():

    keyword = search_entry.get().lower()

    table.delete(*table.get_children())

    for student in students:

        if keyword in student["name"].lower():

            table.insert(
                "",
                END,
                values=(
                    student["name"],
                    student["id"],
                    student["mark1"],
                    student["mark2"],
                    student["mark3"],
                    round(student["average"], 2),
                    student["grade"]
                )
            )

# =========================================================
# RANK STUDENTS
# =========================================================

def rank_students():

    ranked = sorted(
        students,
        key=lambda x: x["average"],
        reverse=True
    )

    table.delete(*table.get_children())

    rank = 1

    for student in ranked:

        table.insert(
            "",
            END,
            values=(
                f"#{rank} " + student["name"],
                student["id"],
                student["mark1"],
                student["mark2"],
                student["mark3"],
                round(student["average"], 2),
                student["grade"]
            )
        )

        rank += 1

# =========================================================
# TITLE
# =========================================================

title = Label(
    window,
    text="Student Performance Manager",
    font=("Georgia", 30, "bold"),
    bg="#E6CFA7",
    fg="#3A4B41"
)

title.pack(pady=20)

# =========================================================
# MAIN FRAME
# =========================================================

main_frame = Frame(
    window,
    bg="#E6CFA7"
)

main_frame.pack(fill=BOTH, expand=True)

# =========================================================
# LEFT PANEL
# =========================================================

left_frame = Frame(
    main_frame,
    bg="#3A4B41",
    width=400,
    height=700
)

left_frame.pack(side=LEFT, fill=Y, padx=20, pady=10)

left_frame.pack_propagate(False)

# =========================================================
# FORM TITLE
# =========================================================

form_title = Label(
    left_frame,
    text="Add Student",
    font=("Georgia", 24, "bold"),
    bg="#3A4B41",
    fg="#E6CFA7"
)

form_title.pack(pady=20)

# =========================================================
# INPUT STYLES
# =========================================================

label_style = {
    "font": ("Segoe UI", 13),
    "bg": "#3A4B41",
    "fg": "#E6CFA7"
}

entry_style = {
    "font": ("Segoe UI", 13),
    "bd": 0,
    "relief": FLAT,
    "bg": "#FAF7F2",
    "fg": "#3A4B41",
    "insertbackground": "#3A4B41"
}

# =========================================================
# NAME
# =========================================================

Label(
    left_frame,
    text="Student Name",
    **label_style
).pack(anchor="w", padx=30)

entry_name = Entry(
    left_frame,
    width=28,
    **entry_style
)

entry_name.pack(pady=10, ipady=8)

# =========================================================
# STUDENT ID
# =========================================================

Label(
    left_frame,
    text="Student ID",
    **label_style
).pack(anchor="w", padx=30)

entry_id = Entry(
    left_frame,
    width=28,
    **entry_style
)

entry_id.pack(pady=10, ipady=8)

# =========================================================
# MARK 1
# =========================================================

Label(
    left_frame,
    text="Mark 1",
    **label_style
).pack(anchor="w", padx=30)

entry_mark1 = Entry(
    left_frame,
    width=28,
    **entry_style
)

entry_mark1.pack(pady=10, ipady=8)

# =========================================================
# MARK 2
# =========================================================

Label(
    left_frame,
    text="Mark 2",
    **label_style
).pack(anchor="w", padx=30)

entry_mark2 = Entry(
    left_frame,
    width=28,
    **entry_style
)

entry_mark2.pack(pady=10, ipady=8)

# =========================================================
# MARK 3
# =========================================================

Label(
    left_frame,
    text="Mark 3",
    **label_style
).pack(anchor="w", padx=30)

entry_mark3 = Entry(
    left_frame,
    width=28,
    **entry_style
)

entry_mark3.pack(pady=10, ipady=8)

# =========================================================
# BUTTONS
# =========================================================

Button(
    left_frame,
    text="Add Student",
    font=("Segoe UI", 13, "bold"),
    bg="#E6CFA7",
    fg="#3A4B41",
    activebackground="#D8BE90",
    activeforeground="#3A4B41",
    width=20,
    height=2,
    bd=0,
    command=add_student,
    cursor="hand2"
).pack(pady=15)

Button(
    left_frame,
    text="Delete Student",
    font=("Segoe UI", 13, "bold"),
    bg="#5C3D2E",
    fg="#E6CFA7",
    activebackground="#4A2F22",
    activeforeground="#E6CFA7",
    width=20,
    height=2,
    bd=0,
    command=delete_student,
    cursor="hand2"
).pack(pady=10)

Button(
    left_frame,
    text="Rank Students",
    font=("Segoe UI", 13, "bold"),
    bg="#7A5C3E",
    fg="#E6CFA7",
    activebackground="#65492F",
    activeforeground="#E6CFA7",
    width=20,
    height=2,
    bd=0,
    command=rank_students,
    cursor="hand2"
).pack(pady=10)

# =========================================================
# RIGHT PANEL
# =========================================================

right_frame = Frame(
    main_frame,
    bg="#F8F5EF",
    width=900,
    height=700
)

right_frame.pack(side=RIGHT, fill=BOTH, expand=True, padx=20, pady=10)

# =========================================================
# SEARCH BAR
# =========================================================

search_frame = Frame(
    right_frame,
    bg="#E6CFA7"
)

search_frame.pack(fill=X, pady=20)

search_entry = Entry(
    search_frame,
    font=("Segoe UI", 13),
    width=30,
    bd=0,
    relief=FLAT,
    bg="#FAF7F2",
    fg="#3A4B41",
    insertbackground="#3A4B41"
)

search_entry.pack(side=LEFT, padx=20, ipady=8)

Button(
    search_frame,
    text="Search",
    font=("Segoe UI", 12, "bold"),
    bg="#3A4B41",
    fg="#E6CFA7",
    bd=0,
    padx=20,
    pady=8,
    command=search_student,
    cursor="hand2"
).pack(side=LEFT)

Button(
    search_frame,
    text="Show All",
    font=("Segoe UI", 12, "bold"),
    bg="#2D3A33",
    fg="#E6CFA7",
    bd=0,
    padx=20,
    pady=8,
    command=show_students,
    cursor="hand2"
).pack(side=LEFT, padx=10)

# =========================================================
# TABLE
# =========================================================

table_frame = Frame(
    right_frame,
    bg="#F8F5EF"
)

table_frame.pack(fill=BOTH, expand=True, padx=20, pady=10)

style = ttk.Style()

style.theme_use("default")

style.configure(
    "Treeview",
    background="#FAF7F2",
    foreground="#3A4B41",
    rowheight=38,
    fieldbackground="#FAF7F2",
    borderwidth=0,
    font=("Segoe UI", 11)
)

style.configure(
    "Treeview.Heading",
    background="#3A4B41",
    foreground="#E6CFA7",
    font=("Segoe UI", 12, "bold")
)

style.map(
    "Treeview",
    background=[("selected", "#A68A64")],
    foreground=[("selected", "white")]
)

table = ttk.Treeview(
    table_frame,
    columns=(
        "Name",
        "ID",
        "Mark1",
        "Mark2",
        "Mark3",
        "Average",
        "Grade"
    ),
    show="headings"
)

table.heading("Name", text="Name")
table.heading("ID", text="Student ID")
table.heading("Mark1", text="Mark 1")
table.heading("Mark2", text="Mark 2")
table.heading("Mark3", text="Mark 3")
table.heading("Average", text="Average")
table.heading("Grade", text="Grade")

table.column("Name", width=180)
table.column("ID", width=120)
table.column("Mark1", width=90)
table.column("Mark2", width=90)
table.column("Mark3", width=90)
table.column("Average", width=100)
table.column("Grade", width=100)

table.pack(fill=BOTH, expand=True)

# =========================================================
# LOAD EXISTING DATA
# =========================================================

load_data()

show_students()

# =========================================================
# RUN WINDOW
# =========================================================

window.mainloop()