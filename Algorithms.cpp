#include "Algorithms.h"
#include <cstddef>

enum class SortOrder {
    ByFinish,
    ByStart
};

static bool comesBefore(const Course& first, const Course& second,
                        SortOrder order) {
    if (order == SortOrder::ByStart) {
        if (first.start != second.start) {
            return first.start < second.start;
        }
        if (first.finish != second.finish) {
            return first.finish < second.finish;
        }
    } else {
        if (first.finish != second.finish) {
            return first.finish < second.finish;
        }
        if (first.start != second.start) {
            return first.start < second.start;
        }
    }

    return first.id < second.id;
}

static void mergeSortRange(std::vector<Course>& courses,
                           std::vector<Course>& temp,
                           std::size_t left, std::size_t right,
                           SortOrder order) {
    if (right - left <= 1) {
        return;
    }

    std::size_t mid = left + (right - left) / 2;

    mergeSortRange(courses, temp, left, mid, order);
    mergeSortRange(courses, temp, mid, right, order);
    // מיזוג שני החלקים הממוינים
    std::size_t i = left;
    std::size_t j = mid;
    std::size_t k = left;

    while (i < mid && j < right) {
        if (comesBefore(courses[j], courses[i], order)) {
            temp[k++] = courses[j++];
        } else {
            temp[k++] = courses[i++];
        }
    }

    while (i < mid) {
        temp[k++] = courses[i++];
    }

    while (j < right) {
        temp[k++] = courses[j++];
    }

    for (std::size_t index = left; index < right; ++index) {
        courses[index] = temp[index];
    }
}

void mergeSort(std::vector<Course>& courses) {
    std::vector<Course> temp(courses.size());
    mergeSortRange(courses, temp, 0, courses.size(), SortOrder::ByFinish);
}


// Check whether two courses overlap
static bool coursesOverlap(const Course& a, const Course& b) {
    return a.start < b.finish && b.start < a.finish;
}

// Check that no two courses in the subset overlap
static bool isValidSubset(const std::vector<Course>& subset) {
    for (std::size_t i = 0; i < subset.size(); i++) {
        for (std::size_t j = i + 1; j < subset.size(); j++) {
            if (coursesOverlap(subset[i], subset[j])) {
                return false;
            }
        }
    }

    return true;
}

// Generate all possible subsets recursively
static void countSubsets(const std::vector<Course>& courses,
                         std::size_t index,
                         std::vector<Course>& subset,
                         std::size_t& bestCount) {

    // Base case
    if (index == courses.size()) {
        if (isValidSubset(subset)) {
            if (subset.size() > bestCount) {
                bestCount = subset.size();
            }
        }
        return;
    }

    // Include the current course
    subset.push_back(courses[index]);
    countSubsets(courses, index + 1, subset, bestCount);

    // Exclude the current course
    subset.pop_back();
    countSubsets(courses, index + 1, subset, bestCount);
}

std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses) {

    std::vector<Course> subset;
    std::size_t bestCount = 0;

    countSubsets(courses, 0, subset, bestCount);

    return bestCount;


    
}


// Generate all subsets and find the maximum enrollments
static void enrollmentSubsets(
    const std::vector<Course>& courses,
    std::size_t index,
    std::vector<Course>& subset,
    long long& bestEnrollments) {

    if (index == courses.size()) {
        if (isValidSubset(subset)) {
            long long total = 0;

            for (const Course& course : subset) {
                total += course.enrollments;
            }

            if (total > bestEnrollments) {
                bestEnrollments = total;
            }
        }
        return;
    }

    // Include the current course
    subset.push_back(courses[index]);
    enrollmentSubsets(courses, index + 1,
                      subset, bestEnrollments);

    // Exclude the current course
    subset.pop_back();
    enrollmentSubsets(courses, index + 1,
                      subset, bestEnrollments);
}

long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses) {

    std::vector<Course> subset;
    long long bestEnrollments = 0;

    enrollmentSubsets(courses, 0, subset, bestEnrollments);

    return bestEnrollments;
}

// Generate all possible classroom partitions
static void classroomPartitions(
    const std::vector<Course>& courses,
    std::size_t index,
    std::vector<std::vector<Course>>& rooms,
    std::size_t& bestRooms) {

    // Base case
    if (index == courses.size()) {
        for (const auto& room : rooms) {
            if (!isValidSubset(room)) {
                return;
            }
        }

        if (rooms.size() < bestRooms) {
            bestRooms = rooms.size();
        }

        return;
    }

    // Assign the current course to each existing room
    for (std::size_t i = 0; i < rooms.size(); i++) {
        rooms[i].push_back(courses[index]);

        classroomPartitions(courses, index + 1,
                            rooms, bestRooms);

        rooms[i].pop_back();
    }

    // Assign the current course to a new room
    rooms.push_back({courses[index]});

    classroomPartitions(courses, index + 1,
                        rooms, bestRooms);

    rooms.pop_back();
}

std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses) {

    std::vector<std::vector<Course>> rooms;
    std::size_t bestRooms = courses.size();

    classroomPartitions(courses, 0, rooms, bestRooms);

    return bestRooms;
}