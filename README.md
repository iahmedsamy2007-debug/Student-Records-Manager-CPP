# Student Records and Grades Manager (C++)

A C++ console program for managing student records and subject grades. It allows adding students, viewing all records, searching, checking class statistics, and sorting students by their average.

## Features

* **Add Student:** Enter a unique student ID, full name, and grades for 3 subjects. The program automatically calculates the average, letter grade (`A` to `F`), and Pass/Fail status.
* **Display All Records:** Print all saved students in an organized table.
* **Search Student:** Search by exact student ID or by typing part of the student's name (case-insensitive).
* **Class Statistics:** Show the number of passed and failed students, pass percentage, highest and lowest student averages, and the average grade for each subject.
* **Sort by Average:** Sort students from highest to lowest average using Bubble Sort across parallel arrays.
* **Input Validation:** Prevent duplicate IDs, negative numbers, letters instead of numbers, and grades outside the `0–100` range.

## Program Preview

### Sorted Student Records Table
![Sorted Table](screenshots/table.png)

### Search by Student ID
![Search Feature](screenshots/search.png)

## How to Run

1. Compile the code:
   ```bash
   g++ main.cpp -o main
   ```
2. Run the executable:
   ```bash
   ./main
   ```

## Author

* **Ahmed Samy Salah**