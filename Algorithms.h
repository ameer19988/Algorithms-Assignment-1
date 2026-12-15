#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include "Course.h"

void mergeSort(std::vector<Course>& courses);

std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses
);

std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses
);

std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses
);

#endif