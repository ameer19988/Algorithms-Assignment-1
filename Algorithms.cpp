#include "Algorithms.h"
#include <cstddef>
#include <algorithm>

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
// Merge the two sorted halves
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
// COUNT - Greedy Algorithm

std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses)
{
    std::vector<Course> selectedCourses;

    for (const Course& course : sortedCourses)
    {
        if (selectedCourses.empty() ||
            course.start >= selectedCourses.back().finish)
        {
            selectedCourses.push_back(course);
        }
    }

    return selectedCourses;
}

// ROOMS - Greedy Algorithm
std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses)
{
    std::vector<Course> sortedCourses = courses;

    std::vector<Course> temp(sortedCourses.size());

    mergeSortRange(sortedCourses, temp, 0,
                   sortedCourses.size(), SortOrder::ByStart);

    std::vector<std::vector<Course>> rooms;
    std::vector<int> roomFinishTimes;

    for (const Course& course : sortedCourses)
    {
        int bestRoom = -1;

        for (std::size_t i = 0; i < rooms.size(); ++i)
        {
            if (roomFinishTimes[i] <= course.start)
            {
                if (bestRoom == -1 ||
                    roomFinishTimes[i] < roomFinishTimes[bestRoom])
                {
                    bestRoom = static_cast<int>(i);
                }
            }
        }

        if (bestRoom == -1)
        {
            rooms.push_back({course});
            roomFinishTimes.push_back(course.finish);
        }
        else
        {
            rooms[bestRoom].push_back(course);
            roomFinishTimes[bestRoom] = course.finish;
        }
    }

    return rooms;
}
    
// ENROLLMENTS - Dynamic Programming
std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses)
{
    int n = static_cast<int>(sortedCourses.size());

    std::vector<int> p(n, -1);

    for (int j = 0; j < n; ++j)
    {
        for (int i = j - 1; i >= 0; --i)
        {
            if (sortedCourses[i].finish <= sortedCourses[j].start)
            {
                p[j] = i;
                break;
            }
        }
    }

    // Build the DP table
std::vector<long long> dp(n + 1, 0);

for (int j = 1; j <= n; ++j)
{
    long long include =
        sortedCourses[j - 1].enrollments + dp[p[j - 1] + 1];

    long long exclude = dp[j - 1];

    if (include > exclude)
    {
        dp[j] = include;
    }
    else
    {
        dp[j] = exclude;
    }
}

// Reconstruct the selected courses
std::vector<Course> selectedCourses;

int j = n;

while (j > 0)
{
    long long include =
        sortedCourses[j - 1].enrollments + dp[p[j - 1] + 1];

    long long exclude = dp[j - 1];

    if (include > exclude)
    {
        selectedCourses.push_back(sortedCourses[j - 1]);
        j = p[j - 1] + 1;
    }
    else
    {
        --j;
    }
}

std::reverse(selectedCourses.begin(), selectedCourses.end());

return selectedCourses;
    
}