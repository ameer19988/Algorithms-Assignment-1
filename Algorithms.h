#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include <cstddef>
#include "Course.h"

void mergeSort(std::vector<Course>& courses);

std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses);

//editttttttttttttttttttttttttttttt
    long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses);


    std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses);

#endif