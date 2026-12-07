# Attendance Shortage & Condonation Analyzer

## About the Project
This is a simple C++ console-based project that manages student attendance records.

It reads student data from a text file, calculates attendance percentages, identifies students with less than 75% attendance, and checks their eligibility for condonation.

## Features
- Reads attendance data from a text file.
- Calculates subject-wise attendance.
- Calculates overall attendance.
- Identifies students below 75% attendance.
- Checks medical certificate and sports representation.
- Reports invalid data lines.
- Generates a separate shortage report.

## Technologies Used
- C++
- File Handling
- Object-Oriented Programming (OOP)

## OOP Concepts Used
- Classes and Objects
- Constructors
- Encapsulation
- Structures
- Member Functions

## Project Files
- OOPS.cpp – Main C++ source code.
- attendance.txt – Input file containing student attendance data.
- shortage_report.txt – Generated attendance shortage report.

## Input File Format
RollNo|Name|Subject|ClassesHeld|ClassesAttended|Medical|Sports

Example:
101|Rahul|C++|40|30|Y|N

## How to Run
1. Download or clone this repository.
2. Open the project in VS Code.
3. Keep attendance.txt in the same folder as the program.
4. Compile the code:

g++ OOPS.cpp -o attendance

5. Run the program:

Windows:
attendance.exe

Linux:
./attendance

## Project Objective
The main objective of this project is to understand Object-Oriented Programming and file handling in C++ through a real-world college attendance management problem.

## Author
Ritesh Biwal

B.Tech – Computer Science Engineering

Arya College of Engineering, Jaipur

Thank You!
