#include "algorithms.h"
#include <algorithm>

// Bubble Sort: repeatedly swap adjacent elements if they are in the wrong order.
// Here we sort by grade in descending order (highest first).
void bubbleSortByGradeDesc(std::vector<Student>& students) {
    size_t n = students.size();
    for (size_t i = 0; i < n; i++) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < n - i; j++) {
            if (students[j].grade < students[j + 1].grade) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
                swapped = true;
            }
        }
        // If no swaps happened, the array is already sorted.
        if (!swapped) break;
    }
}

// Merge two sorted halves into one sorted range (descending by grade).
static void mergeRange(std::vector<Student>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    std::vector<Student> L(n1);
    std::vector<Student> R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].grade >= R[j].grade) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

static void mergeSortRec(std::vector<Student>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortRec(arr, left, mid);
    mergeSortRec(arr, mid + 1, right);
    mergeRange(arr, left, mid, right);
}

// Merge Sort: divide the array into halves, sort them, then merge.
// Time complexity O(n log n), used here only for comparison.
void mergeSortByGradeDesc(std::vector<Student>& students) {
    if (students.size() <= 1) return;
    mergeSortRec(students, 0, static_cast<int>(students.size()) - 1);
}

// Quick Sort: partition into grades above, equal to, and below the pivot.
// Recurse on the smaller partition to keep stack usage O(log n).
static void quickSortRange(std::vector<Student>& arr, int left, int right) {
    while (left < right) {
        const int pivot = arr[left + (right - left) / 2].grade;
        int higher = left, current = left, lower = right;
        while (current <= lower) {
            if (arr[current].grade > pivot) {
                std::swap(arr[higher++], arr[current++]);
            } else if (arr[current].grade < pivot) {
                std::swap(arr[current], arr[lower--]);
            } else {
                ++current;
            }
        }
        if (higher - left < right - lower) {
            quickSortRange(arr, left, higher - 1);
            left = lower + 1;
        } else {
            quickSortRange(arr, lower + 1, right);
            right = higher - 1;
        }
    }
}

// Sort by grade in descending order. Equal grades need not retain their order.
void quickSortByGradeDesc(std::vector<Student>& students) {
    if (students.size() <= 1) return;
    quickSortRange(students, 0, static_cast<int>(students.size()) - 1);
}

// Linear Search: check each element one by one until we find the name.
// Returns the index of the student, or -1 if not found.
int linearSearchByName(const std::vector<Student>& students, const std::string& name) {
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].name == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Simple insertion sort by ID ascending (used to prepare data for binary search).
// Kept simple and easy to explain.
void sortByIdAsc(std::vector<Student>& students) {
    for (size_t i = 1; i < students.size(); i++) {
        Student key = students[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && students[j].id > key.id) {
            students[j + 1] = students[j];
            j--;
        }
        students[j + 1] = key;
    }
}

// Binary Search: works on a list sorted by ID.
// Repeatedly checks the middle element and halves the search range.
// Returns the index of the student, or -1 if not found.
int binarySearchById(const std::vector<Student>& studentsSortedById, int id) {
    int left = 0;
    int right = static_cast<int>(studentsSortedById.size()) - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (studentsSortedById[mid].id == id) {
            return mid;
        } else if (studentsSortedById[mid].id < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}
