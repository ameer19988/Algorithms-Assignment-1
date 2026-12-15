#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"
#include <random>
#include <string>
#include <sstream>


TEST_CASE("Merge sort orders courses by finish time")
{
    std::vector<Course> courses = {
        {"C", 660, 720, 10},
        {"A", 540, 600, 20},
        {"B", 600, 660, 30}
    };

    mergeSort(courses);

    REQUIRE(courses.size() == 3);

    CHECK(courses[0].id == "A");
    CHECK(courses[1].id == "B");
    CHECK(courses[2].id == "C");
}

TEST_CASE("Merge sort handles equal finish and start times")
{
    std::vector<Course> courses = {
        {"C", 570, 660, 10},
        {"B", 540, 660, 20},
        {"A", 540, 660, 30},
        {"D", 480, 600, 40}
    };

    mergeSort(courses);

    REQUIRE(courses.size() == 4);

    CHECK(courses[0].id == "D");
    CHECK(courses[1].id == "A");
    CHECK(courses[2].id == "B");
    CHECK(courses[3].id == "C");
}


TEST_CASE("Merge sort preserves course data")
{
    std::vector<Course> courses = {
        {"B", 600, 660, 20},
        {"A", 540, 600, 10}
    };

    mergeSort(courses);

    REQUIRE(courses.size() == 2);

    CHECK(courses[0].id == "A");
    CHECK(courses[0].start == 540);
    CHECK(courses[0].finish == 600);
    CHECK(courses[0].enrollments == 10);

    CHECK(courses[1].id == "B");
    CHECK(courses[1].start == 600);
    CHECK(courses[1].finish == 660);
    CHECK(courses[1].enrollments == 20);
}

TEST_CASE("COUNT matches exhaustive solution")
{
    std::vector<Course> courses = {
        {"Algorithms", 540, 600, 4},
        {"Databases", 600, 660, 4},
        {"Operating_Systems", 540, 660, 11}
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    std::vector<Course> selected = selectCourses(sortedCourses);

    REQUIRE(selected.size() == 2);

    CHECK(selected[0].id == "Algorithms");
    CHECK(selected[1].id == "Databases");

    CHECK(selected.size() == optimalCountExhaustive(courses));
}

TEST_CASE("ROOMS matches exhaustive solution")
{
    std::vector<Course> courses = {
        {"Algorithms", 540, 600, 4},
        {"Databases", 600, 660, 4},
        {"Operating_Systems", 540, 660, 11}
    };

    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    REQUIRE(rooms.size() == 2);

    REQUIRE(rooms[0].size() == 2);
    REQUIRE(rooms[1].size() == 1);

    CHECK(rooms[0][0].id == "Algorithms");
    CHECK(rooms[0][1].id == "Databases");
    CHECK(rooms[1][0].id == "Operating_Systems");

    CHECK(rooms.size() == minClassroomsExhaustive(courses));
}


TEST_CASE("ENROLLMENTS matches exhaustive solution")
{
    std::vector<Course> courses = {
        {"Algorithms", 540, 600, 4},
        {"Databases", 600, 660, 4},
        {"Operating_Systems", 540, 660, 11}
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    std::vector<Course> selected = selectCoursesDP(sortedCourses);

    REQUIRE(selected.size() == 1);

    CHECK(selected[0].id == "Operating_Systems");

    long long totalEnrollments = 0;

    for (const Course& course : selected)
    {
        totalEnrollments += course.enrollments;
    }

    CHECK(totalEnrollments == 11);

    CHECK(totalEnrollments == optimalEnrollmentsExhaustive(courses));
}


TEST_CASE("Empty input")
{
    std::vector<Course> courses;

    mergeSort(courses);

    CHECK(courses.empty());

    CHECK(selectCourses(courses).empty());
    CHECK(allocateClassrooms(courses).empty());
    CHECK(selectCoursesDP(courses).empty());

    CHECK(optimalCountExhaustive(courses) == 0);
    CHECK(minClassroomsExhaustive(courses) == 0);
    CHECK(optimalEnrollmentsExhaustive(courses) == 0);
}

TEST_CASE("Single course")
{
    std::vector<Course> courses = {
        {"Algorithms", 540, 600, 25}
    };

    mergeSort(courses);

    std::vector<Course> selected = selectCourses(courses);
    std::vector<Course> selectedDP = selectCoursesDP(courses);
    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    REQUIRE(selected.size() == 1);
    REQUIRE(selectedDP.size() == 1);
    REQUIRE(rooms.size() == 1);
    REQUIRE(rooms[0].size() == 1);

    CHECK(selected[0].id == "Algorithms");
    CHECK(selectedDP[0].id == "Algorithms");
    CHECK(rooms[0][0].id == "Algorithms");

    CHECK(selected.size() == optimalCountExhaustive(courses));
    CHECK(rooms.size() == minClassroomsExhaustive(courses));
    CHECK(selectedDP[0].enrollments ==
          optimalEnrollmentsExhaustive(courses));
}


TEST_CASE("Courses touching at endpoints")
{
    std::vector<Course> courses = {
        {"A", 540, 600, 10},
        {"B", 600, 660, 20},
        {"C", 660, 720, 30}
    };

    mergeSort(courses);

    std::vector<Course> selected = selectCourses(courses);
    std::vector<Course> selectedDP = selectCoursesDP(courses);
    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    CHECK(selected.size() == 3);
    CHECK(selectedDP.size() == 3);

    REQUIRE(rooms.size() == 1);
    CHECK(rooms[0].size() == 3);

    long long totalEnrollments = 0;

    for (const Course& course : selectedDP)
    {
        totalEnrollments += course.enrollments;
    }

    CHECK(totalEnrollments == 60);

    CHECK(selected.size() == optimalCountExhaustive(courses));
    CHECK(rooms.size() == minClassroomsExhaustive(courses));
    CHECK(totalEnrollments == optimalEnrollmentsExhaustive(courses));
}


TEST_CASE("All courses overlap")
{
    std::vector<Course> courses = {
        {"A", 540, 660, 10},
        {"B", 570, 690, 30},
        {"C", 600, 720, 20}
    };

    mergeSort(courses);

    std::vector<Course> selected = selectCourses(courses);
    std::vector<Course> selectedDP = selectCoursesDP(courses);
    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    REQUIRE(selected.size() == 1);
    CHECK(selected[0].id == "A");

    REQUIRE(selectedDP.size() == 1);
    CHECK(selectedDP[0].id == "B");
    CHECK(selectedDP[0].enrollments == 30);

    REQUIRE(rooms.size() == 3);

    CHECK(rooms[0].size() == 1);
    CHECK(rooms[1].size() == 1);
    CHECK(rooms[2].size() == 1);

    CHECK(selected.size() == optimalCountExhaustive(courses));
    CHECK(rooms.size() == minClassroomsExhaustive(courses));
    CHECK(selectedDP[0].enrollments ==
          optimalEnrollmentsExhaustive(courses));
}


TEST_CASE("Identical times and equal enrollments")
{
    std::vector<Course> courses = {
        {"Databases", 540, 600, 5},
        {"Algorithms", 540, 600, 5},
        {"Operating_Systems", 600, 660, 2}
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    std::vector<Course> selected = selectCourses(sortedCourses);
    std::vector<Course> selectedDP = selectCoursesDP(sortedCourses);
    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    REQUIRE(selected.size() == 2);
    CHECK(selected[0].id == "Algorithms");
    CHECK(selected[1].id == "Operating_Systems");

    REQUIRE(selectedDP.size() == 2);
    CHECK(selectedDP[0].id == "Algorithms");
    CHECK(selectedDP[1].id == "Operating_Systems");

    REQUIRE(rooms.size() == 2);
    REQUIRE(rooms[0].size() == 2);
    REQUIRE(rooms[1].size() == 1);

    CHECK(rooms[0][0].id == "Algorithms");
    CHECK(rooms[0][1].id == "Operating_Systems");
    CHECK(rooms[1][0].id == "Databases");

    long long totalEnrollments = 0;

    for (const Course& course : selectedDP)
    {
        totalEnrollments += course.enrollments;
    }

    CHECK(totalEnrollments == 7);

    CHECK(selected.size() == optimalCountExhaustive(courses));
    CHECK(rooms.size() == minClassroomsExhaustive(courses));
    CHECK(totalEnrollments == optimalEnrollmentsExhaustive(courses));
}

TEST_CASE("ROOMS chooses earliest available classroom")
{
    std::vector<Course> courses = {
        {"D", 660, 720, 40},
        {"B", 570, 600, 20},
        {"A", 540, 630, 10},
        {"C", 630, 660, 30}
    };

    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    REQUIRE(rooms.size() == 2);

    REQUIRE(rooms[0].size() == 2);
    REQUIRE(rooms[1].size() == 2);

    CHECK(rooms[0][0].id == "A");
    CHECK(rooms[0][1].id == "D");

    CHECK(rooms[1][0].id == "B");
    CHECK(rooms[1][1].id == "C");

    CHECK(rooms.size() == minClassroomsExhaustive(courses));

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    std::vector<Course> selected = selectCourses(sortedCourses);
    std::vector<Course> selectedDP = selectCoursesDP(sortedCourses);

    long long totalEnrollments = 0;

    for (const Course& course : selectedDP)
    {
        totalEnrollments += course.enrollments;
    }

    CHECK(selected.size() == optimalCountExhaustive(courses));
    CHECK(totalEnrollments == optimalEnrollmentsExhaustive(courses));
}

TEST_CASE("DP finds non-immediate compatible predecessor")
{
    std::vector<Course> courses = {
        {"A", 540, 600, 4},
        {"B", 570, 630, 10},
        {"C", 600, 660, 8}
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    std::vector<Course> selectedDP =
        selectCoursesDP(sortedCourses);

    REQUIRE(selectedDP.size() == 2);

    CHECK(selectedDP[0].id == "A");
    CHECK(selectedDP[1].id == "C");

    long long totalEnrollments = 0;

    for (const Course& course : selectedDP)
    {
        totalEnrollments += course.enrollments;
    }

    CHECK(totalEnrollments == 12);

    CHECK(totalEnrollments == optimalEnrollmentsExhaustive(courses));

    CHECK(selectCourses(sortedCourses).size() ==
          optimalCountExhaustive(courses));

    CHECK(allocateClassrooms(courses).size() ==
          minClassroomsExhaustive(courses));
}

// Check that no two courses overlap
static void checkNoOverlap(const std::vector<Course>& courses)
{
    for (std::size_t i = 0; i < courses.size(); i++)
    {
        for (std::size_t j = i + 1; j < courses.size(); j++)
        {
            bool overlap = courses[i].start < courses[j].finish &&
               courses[j].start < courses[i].finish;

            CHECK_FALSE(overlap);
        }
    }
}

// Check that courses are unchanged and not duplicated
static void checkValidCourses(
    const std::vector<Course>& selected,
    const std::vector<Course>& original)
{
    for (std::size_t i = 0; i < selected.size(); i++)
    {
        bool found = false;

        for (const Course& course : original)
        {
            if (selected[i].id == course.id &&
                selected[i].start == course.start &&
                selected[i].finish == course.finish &&
                selected[i].enrollments == course.enrollments)
            {
                found = true;
                break;
            }
        }

        CHECK(found);

        for (std::size_t j = i + 1; j < selected.size(); j++)
        {
            CHECK(selected[i].id != selected[j].id);
        }
    }
}

// Verify the validity and optimality of all three algorithms
TEST_CASE("All algorithms return valid solutions")
{
    std::vector<Course> courses = {
        {"D", 630, 720, 15},
        {"B", 570, 630, 20},
        {"A", 540, 600, 10},
        {"C", 600, 660, 30}
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    std::vector<Course> selected = selectCourses(sortedCourses);
    std::vector<Course> selectedDP = selectCoursesDP(sortedCourses);
    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    // Validate COUNT
    checkNoOverlap(selected);
    checkValidCourses(selected, courses);

    // Validate ENROLLMENTS
    checkNoOverlap(selectedDP);
    checkValidCourses(selectedDP, courses);

    // Validate ROOMS
    std::vector<Course> allAssigned;

    for (const auto& room : rooms)
    {
        CHECK_FALSE(room.empty());
        checkNoOverlap(room);

        for (const Course& course : room)
        {
            allAssigned.push_back(course);
        }
    }

    CHECK(allAssigned.size() == courses.size());
    checkValidCourses(allAssigned, courses);

    // Compare with exhaustive solutions
    long long totalEnrollments = 0;

    for (const Course& course : selectedDP)
    {
        totalEnrollments += course.enrollments;
    }

    CHECK(selected.size() == optimalCountExhaustive(courses));
    CHECK(rooms.size() == minClassroomsExhaustive(courses));
    CHECK(totalEnrollments == optimalEnrollmentsExhaustive(courses));
}


// Validate solutions for more than five courses
TEST_CASE("All algorithms handle larger inputs")
{
    std::vector<Course> courses = {
        {"F", 690, 750, 20},
        {"C", 570, 660, 30},
        {"A", 540, 600, 10},
        {"E", 660, 720, 25},
        {"B", 600, 630, 15},
        {"D", 630, 690, 40},
        {"G", 750, 810, 35}
    };

    std::vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    std::vector<Course> selected = selectCourses(sortedCourses);
    std::vector<Course> selectedDP = selectCoursesDP(sortedCourses);
    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    // Validate COUNT
    checkNoOverlap(selected);
    checkValidCourses(selected, courses);

    // Validate ENROLLMENTS
    checkNoOverlap(selectedDP);
    checkValidCourses(selectedDP, courses);

    // Validate ROOMS
    std::vector<Course> allAssigned;

    for (const auto& room : rooms)
    {
        CHECK_FALSE(room.empty());
        checkNoOverlap(room);

        for (const Course& course : room)
        {
            allAssigned.push_back(course);
        }
    }

    CHECK(allAssigned.size() == courses.size());
    checkValidCourses(allAssigned, courses);
}

// Compare algorithms with exhaustive solutions on random inputs
TEST_CASE("Random inputs match exhaustive solutions")
{
    std::mt19937 generator(42);

    std::uniform_int_distribution<int> startDist(480, 900);
    std::uniform_int_distribution<int> durationDist(30, 120);
    std::uniform_int_distribution<int> enrollmentDist(1, 100);

    for (int test = 0; test < 100; ++test)
    {
        std::vector<Course> courses;

        int n = test % 6;

        // Generate random courses
        for (int i = 0; i < n; ++i)
        {
            int start = startDist(generator);
            int finish = start + durationDist(generator);

            courses.push_back({
                "Course" + std::to_string(i),
                start,
                finish,
                enrollmentDist(generator)
            });
        }

        // Record input details in case of failure
        std::ostringstream input;
        input << n << "\n";

        for (const Course& course : courses)
        {
            input << course.id << " "
                  << course.start << " "
                  << course.finish << " "
                  << course.enrollments << "\n";
        }

        INFO(input.str());

        std::vector<Course> sortedCourses = courses;
        mergeSort(sortedCourses);

        auto selected = selectCourses(sortedCourses);
        auto selectedDP = selectCoursesDP(sortedCourses);
        auto rooms = allocateClassrooms(courses);

        long long totalEnrollments = 0;

        for (const Course& course : selectedDP)
        {
            totalEnrollments += course.enrollments;
        }

        // Compare with exhaustive solutions
        CHECK(selected.size() == optimalCountExhaustive(courses));
        CHECK(rooms.size() == minClassroomsExhaustive(courses));
        CHECK(totalEnrollments ==
              optimalEnrollmentsExhaustive(courses));

        // Validate selected courses
        checkNoOverlap(selected);
        checkValidCourses(selected, courses);

        checkNoOverlap(selectedDP);
        checkValidCourses(selectedDP, courses);

        // Validate classroom assignments
        std::vector<Course> allAssigned;

        for (const auto& room : rooms)
        {
            CHECK_FALSE(room.empty());
            checkNoOverlap(room);

            for (const Course& course : room)
            {
                allAssigned.push_back(course);
            }
        }

        CHECK(allAssigned.size() == courses.size());
        checkValidCourses(allAssigned, courses);
    }
}