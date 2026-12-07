#include <iostream>
#include <vector>

#include "Course.h"
#include "Algorithms.h"

int main() {
    int n;
    std::cin >> n;

    std::vector<Course> courses;

    for (int i = 0; i < n; ++i) {
        Course course;

        std::cin >> course.id
                 >> course.start
                 >> course.finish
                 >> course.enrollments;

        courses.push_back(course);
    }

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    return 0;
}