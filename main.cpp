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

    // COUNT - Greedy Algorithm
std::vector<Course> selected = selectCourses(sortedCourses);

long long totalEnrollments = 0;

for (const Course& course : selected) {
    totalEnrollments += course.enrollments;
}

std::cout << "COUNT\n";
std::cout << selected.size() << " " << totalEnrollments << "\n";

for (const Course& course : selected) {
    std::cout << course.id << " "
              << course.start << " "
              << course.finish << " "
              << course.enrollments << "\n";
}


// ROOMS - Greedy Algorithm
std::vector<std::vector<Course>> rooms = allocateClassrooms(courses);

std::cout << "ROOMS\n";
std::cout << rooms.size() << "\n";

for (std::size_t i = 0; i < rooms.size(); ++i)
{
    for (const Course& course : rooms[i])
    {
        std::cout << i + 1 << " "
                  << course.id << " "
                  << course.start << " "
                  << course.finish << " "
                  << course.enrollments << "\n";
    }
}

// ENROLLMENTS - Dynamic Programming
std::vector<Course> selectedDP = selectCoursesDP(sortedCourses);

long long totalEnrollmentsDP = 0;

for (const Course& course : selectedDP)
{
    totalEnrollmentsDP += course.enrollments;
}

std::cout << "ENROLLMENTS\n";
std::cout << selectedDP.size() << " "
          << totalEnrollmentsDP << "\n";

for (const Course& course : selectedDP)
{
    std::cout << course.id << " "
              << course.start << " "
              << course.finish << " "
              << course.enrollments << "\n";
}

    return 0;
}