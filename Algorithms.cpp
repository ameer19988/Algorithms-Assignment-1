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