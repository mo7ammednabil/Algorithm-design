#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include <string>
#include "student.h"

// Sorting
void bubbleSortByGradeDesc(std::vector<Student>& students);
void mergeSortByGradeDesc(std::vector<Student>& students);
void quickSortByGradeDesc(std::vector<Student>& students);

// Searching
int linearSearchByName(const std::vector<Student>& students, const std::string& name);
int binarySearchById(const std::vector<Student>& studentsSortedById, int id);

// Utility for sorting by id (used for binary search copy)
void sortByIdAsc(std::vector<Student>& students);

#endif