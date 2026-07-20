# Student Academic Record Generator (SARG)

A console-based **Student Academic Record Generator (SARG)** developed in **C++** using only **Programming Fundamentals** concepts. The application provides a complete academic record management system with user authentication, student record management, grading, report generation, merit award allocation, and persistent file storage.

> **Course:** Programming Fundamentals (CC111L)
> **Language:** C++11
> **Paradigm:** Procedural Programming

---

# Features

### Authentication

* User login system
* Role-based access (Admin & Faculty)
* Account blocking/unblocking
* Input validation for secure login

### Academic Record Management

* Create new academic records
* Load previously saved records
* Manage classes, students, and subjects
* Automatic student ID generation

### Assessment Management

* Configure semester subjects
* Credit hour management
* Assessment weightage
* Manual or random marks generation

### Grading System

* Absolute grading
* Relative grading using the normal distribution (bell curve)
* Automatic GPA calculation
* SGPA and CGPA calculation

### Merit Awards

* Rector's Award
* Dean's Award
* Automatic merit list generation

### Reports

* Class reports
* Subject reports
* Individual student report cards
* Award list generation

### Data Persistence

* File handling using `fstream`
* Structured database folders
* Load and save records across sessions

---

# Programming Concepts Used

This project was intentionally built using only Programming Fundamentals concepts.

* Functions
* Arrays
* Dynamic memory allocation
* Pointers
* 3D dynamic arrays
* Conditional statements
* Loops
* Strings
* File handling (`fstream`)
* Modular programming
* Input validation

**No Object-Oriented Programming (OOP), STL containers, or external libraries were used.**

---

# Project Structure

```text
Student-Academic-Record-Generator/
│
├── SARG.cpp
├── login.txt
├── Awards_List.txt
│
├── Classes_Record/
│
├── Subjects_Record/
│
├── Students_Record/
│
└── README.md
```

---

# Program Workflow

```text
Login
   │
   ▼
Main Menu
   │
   ├── View Previous Records
   ├── Create New Record
   │      │
   │      ├── Subject Setup
   │      ├── Student Registration
   │      ├── Assessment Setup
   │      ├── Marks Entry
   │      ├── Grade Calculation
   │      ├── SGPA & CGPA
   │      ├── Merit Awards
   │      └── Report Generation
   │
   ├── View Merit Awards
   ├── System Settings
   └── Logout
```

---

# Sample Output

The system generates:

* Class reports
* Subject reports
* Student report cards
* Merit award lists

All records are stored automatically for future access.

---

# Input Validation

The application validates user input throughout the system by:

* Preventing invalid data types
* Restricting values to valid ranges
* Preventing empty inputs
* Limiting repeated invalid attempts
* Handling file loading errors gracefully

---

# Future Improvements

* Object-Oriented Programming (OOP) version
* Graphical User Interface (GUI)
* SQLite/MySQL database integration
* Advanced search and filtering
* PDF report generation
* Data visualization dashboard

---

# How to Run

1. Clone this repository.

```bash
git clone https://github.com/your-username/Student-Academic-Record-Generator.git
```

2. Open the project in any C++ IDE.

3. Compile using **GNU C++11** or **ISO C++11**.

4. Ensure the following files and folders remain in the project directory:

* `login.txt`
* `Awards_List.txt`
* `Classes_Record`
* `Subjects_Record`
* `Students_Record`

5. Run the executable.

---

# Screenshots

> Add screenshots here after uploading your project.

* Login Screen
* Main Menu
* Record Creation
* Grade Calculation
* Student Report
* Award List

---

# About the Project

This project was developed as the final Programming Fundamentals project. The objective was to design a complete academic record management system using only foundational C++ concepts. It demonstrates procedural programming, modular design, dynamic memory management, file handling, and algorithmic problem-solving while adhering to Programming Fundamentals constraints.

---

## Author

**Saniya Zahra**

BS Computer Science
University of Management and Technology (UMT)
