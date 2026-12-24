#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <chrono>
#include <random>
#include <iomanip>
#include "student.h"
#include "algorithms.h"

const std::string DATA_FILE = "students.txt";

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool readInt(const std::string& prompt, int& value) {
    std::cout << prompt;
    if (!(std::cin >> value)) {
        clearInput();
        std::cout << "Invalid input. Please enter a number.\n";
        return false;
    }
    clearInput();
    return true;
}

bool readLine(const std::string& prompt, std::string& value) {
    std::cout << prompt;
    std::getline(std::cin, value);
    return true;
}

int findIndexById(const std::vector<Student>& students, int id) {
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

bool isValidGrade(int grade) {
    return grade >= 0 && grade <= 100;
}

void loadStudents(std::vector<Student>& students) {
    std::ifstream in(DATA_FILE);
    if (!in) {
        // No file yet, start with empty list.
        return;
    }
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idStr, name, gradeStr;
        if (!std::getline(ss, idStr, '|')) continue;
        if (!std::getline(ss, name, '|')) continue;
        if (!std::getline(ss, gradeStr, '|')) continue;
        try {
            Student s;
            s.id = std::stoi(idStr);
            s.name = name;
            s.grade = std::stoi(gradeStr);
            // Basic validation when loading
            if (s.id > 0 && isValidGrade(s.grade) && findIndexById(students, s.id) == -1) {
                students.push_back(s);
            }
        } catch (...) {
            // Skip malformed lines
        }
    }
}

void saveStudents(const std::vector<Student>& students) {
    std::ofstream out(DATA_FILE);
    if (!out) {
        std::cout << "Error: could not save to " << DATA_FILE << "\n";
        return;
    }
    for (const auto& s : students) {
        out << s.id << "|" << s.name << "|" << s.grade << "\n";
    }
}

void displayStudent(const Student& s) {
    std::cout << "ID: " << s.id << " | Name: " << s.name << " | Grade: " << s.grade << "\n";
}

void displayAll(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students to display.\n";
        return;
    }
    std::cout << "---- Student List (" << students.size() << ") ----\n";
    for (const auto& s : students) {
        displayStudent(s);
    }
}

void addStudent(std::vector<Student>& students) {
    int id, grade;
    std::string name;

    if (!readInt("Enter student ID (positive integer): ", id)) return;
    if (id <= 0) {
        std::cout << "ID must be a positive integer.\n";
        return;
    }
    if (findIndexById(students, id) != -1) {
        std::cout << "Error: A student with ID " << id << " already exists.\n";
        return;
    }

    readLine("Enter student name: ", name);
    if (name.empty()) {
        std::cout << "Name cannot be empty.\n";
        return;
    }
    // Avoid '|' because we use it as a delimiter in the file.
    if (name.find('|') != std::string::npos) {
        std::cout << "Name cannot contain the '|' character.\n";
        return;
    }

    if (!readInt("Enter grade (0-100): ", grade)) return;
    if (!isValidGrade(grade)) {
        std::cout << "Error: Grade must be between 0 and 100.\n";
        return;
    }

    Student s;
    s.id = id;
    s.name = name;
    s.grade = grade;
    students.push_back(s);
    saveStudents(students);
    std::cout << "Student added successfully.\n";
}

void updateStudent(std::vector<Student>& students) {
    int id;
    if (!readInt("Enter ID of student to update: ", id)) return;
    int idx = findIndexById(students, id);
    if (idx == -1) {
        std::cout << "Student with ID " << id << " not found.\n";
        return;
    }

    std::cout << "Current details: ";
    displayStudent(students[idx]);

    std::string name;
    readLine("Enter new name (leave blank to keep current): ", name);
    if (!name.empty()) {
        if (name.find('|') != std::string::npos) {
            std::cout << "Name cannot contain the '|' character. Update cancelled.\n";
            return;
        }
        students[idx].name = name;
    }

    std::string gradeInput;
    readLine("Enter new grade 0-100 (leave blank to keep current): ", gradeInput);
    if (!gradeInput.empty()) {
        try {
            int grade = std::stoi(gradeInput);
            if (!isValidGrade(grade)) {
                std::cout << "Invalid grade. Update cancelled.\n";
                return;
            }
            students[idx].grade = grade;
        } catch (...) {
            std::cout << "Invalid grade input. Update cancelled.\n";
            return;
        }
    }

    saveStudents(students);
    std::cout << "Student updated successfully.\n";
}

void deleteStudent(std::vector<Student>& students) {
    int id;
    if (!readInt("Enter ID of student to delete: ", id)) return;
    int idx = findIndexById(students, id);
    if (idx == -1) {
        std::cout << "Student with ID " << id << " not found.\n";
        return;
    }
    std::cout << "Deleting: ";
    displayStudent(students[idx]);
    students.erase(students.begin() + idx);
    saveStudents(students);
    std::cout << "Student deleted successfully.\n";
}

void searchById(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students in the system.\n";
        return;
    }
    int id;
    if (!readInt("Enter ID to search: ", id)) return;

    // Binary search requires a sorted copy (by ID).
    std::vector<Student> copy = students;
    sortByIdAsc(copy);
    int idx = binarySearchById(copy, id);
    if (idx == -1) {
        std::cout << "Student with ID " << id << " not found.\n";
    } else {
        std::cout << "Student found:\n";
        displayStudent(copy[idx]);
    }
}

void searchByName(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students in the system.\n";
        return;
    }
    std::string name;
    readLine("Enter exact name to search: ", name);
    if (name.empty()) {
        std::cout << "Name cannot be empty.\n";
        return;
    }
    int idx = linearSearchByName(students, name);
    if (idx == -1) {
        std::cout << "Student with name '" << name << "' not found.\n";
    } else {
        std::cout << "Student found:\n";
        displayStudent(students[idx]);
    }
}

void sortAndDisplayByGrade(std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students to sort.\n";
        return;
    }
    // Sort the actual list by grade (highest first) using Bubble Sort.
    bubbleSortByGradeDesc(students);
    saveStudents(students); // keep file in same order for consistency
    std::cout << "Students sorted by grade (highest first) using Bubble Sort:\n";
    displayAll(students);
}

void quickSortAndDisplayByGrade(std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students to sort.\n";
        return;
    }
    quickSortByGradeDesc(students);
    saveStudents(students);
    std::cout << "Students sorted by grade (highest first) using Quick Sort:\n";
    displayAll(students);
}

void displayTop10(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students to display.\n";
        return;
    }
    std::vector<Student> copy = students;
    bubbleSortByGradeDesc(copy);
    size_t count = copy.size() < 10 ? copy.size() : 10;
    std::cout << "---- Top " << count << " Students ----\n";
    for (size_t i = 0; i < count; i++) {
        std::cout << (i + 1) << ". ";
        displayStudent(copy[i]);
    }
}

std::vector<Student> generateRandomStudents(int n) {
    std::vector<Student> list;
    list.reserve(n);
    std::mt19937 rng(42); // fixed seed for reproducibility
    std::uniform_int_distribution<int> gradeDist(0, 100);
    for (int i = 0; i < n; i++) {
        Student s;
        s.id = i + 1;
        s.name = "Student_" + std::to_string(i + 1);
        s.grade = gradeDist(rng);
        list.push_back(s);
    }
    // Shuffle grades a bit by swapping with random indices
    std::uniform_int_distribution<int> indexDist(0, n - 1);
    for (int i = 0; i < n; i++) {
        int j = indexDist(rng);
        std::swap(list[i].grade, list[j].grade);
    }
    return list;
}

void compareSorts() {
    std::vector<int> sizes = {1000, 5000, 10000};
    std::cout << "Comparing Bubble Sort vs Merge Sort (by grade, descending)\n";
    std::cout << "Times are in milliseconds (ms).\n";
    std::cout << "-------------------------------------------------------------\n";
    std::cout << std::left << std::setw(15) << "Data Size"
              << std::setw(20) << "Bubble Sort (ms)"
              << std::setw(20) << "Merge Sort (ms)" << "\n";
    std::cout << "-------------------------------------------------------------\n";

    for (int n : sizes) {
        std::vector<Student> original = generateRandomStudents(n);
        std::vector<Student> bubbleCopy = original;
        std::vector<Student> mergeCopy = original;

        auto startBubble = std::chrono::high_resolution_clock::now();
        bubbleSortByGradeDesc(bubbleCopy);
        auto endBubble = std::chrono::high_resolution_clock::now();
        auto bubbleMs = std::chrono::duration_cast<std::chrono::milliseconds>(endBubble - startBubble).count();

        auto startMerge = std::chrono::high_resolution_clock::now();
        mergeSortByGradeDesc(mergeCopy);
        auto endMerge = std::chrono::high_resolution_clock::now();
        auto mergeMs = std::chrono::duration_cast<std::chrono::milliseconds>(endMerge - startMerge).count();

        std::cout << std::left << std::setw(15) << n
                  << std::setw(20) << bubbleMs
                  << std::setw(20) << mergeMs << "\n";
    }
    std::cout << "-------------------------------------------------------------\n";
    std::cout << "Note: Bubble Sort is O(n^2). Merge Sort is O(n log n).\n";
    std::cout << "Merge Sort is usually much faster on larger datasets.\n";
}

void showMenu() {
    std::cout << "\n===== Student Management and Ranking System =====\n";
    std::cout << "1. Add a student\n";
    std::cout << "2. Update a student\n";
    std::cout << "3. Delete a student\n";
    std::cout << "4. Search by ID (Binary Search)\n";
    std::cout << "5. Search by name (Linear Search)\n";
    std::cout << "6. Sort by grade (Bubble Sort) and display all\n";
    std::cout << "7. Display top 10 students\n";
    std::cout << "8. Compare Bubble Sort vs Merge Sort\n";
    std::cout << "9. Exit\n";
    std::cout << "10. Sort by grade (Quick Sort) and display all\n";
    std::cout << "Choose an option: ";
}

int main() {
    std::vector<Student> students;
    loadStudents(students);
    std::cout << "Loaded " << students.size() << " student(s) from " << DATA_FILE << ".\n";

    bool running = true;
    while (running) {
        showMenu();
        int choice;
        if (!(std::cin >> choice)) {
            clearInput();
            std::cout << "Invalid input. Please enter a number from 1 to 10.\n";
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                addStudent(students);
                break;
            case 2:
                updateStudent(students);
                break;
            case 3:
                deleteStudent(students);
                break;
            case 4:
                searchById(students);
                break;
            case 5:
                searchByName(students);
                break;
            case 6:
                sortAndDisplayByGrade(students);
                break;
            case 7:
                displayTop10(students);
                break;
            case 8:
                compareSorts();
                break;
            case 9:
                saveStudents(students);
                std::cout << "Goodbye!\n";
                running = false;
                break;
            case 10:
                quickSortAndDisplayByGrade(students);
                break;
            default:
                std::cout << "Please choose a valid option (1-10).\n";
                break;
        }
    }

    return 0;
}
