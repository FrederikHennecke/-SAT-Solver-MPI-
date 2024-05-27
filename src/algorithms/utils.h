//
// Created by Frederik on 20.05.2024.
//

#ifndef SATMPI_UTILS_H
#define SATMPI_UTILS_H

#pragma once

#include <cstddef>
#include <string>

struct CNF{
    std::size_t n;
    std::size_t m;
    int* arr;
};

void readInput(CNF cnf, const std::string& filename);


#endif //SATMPI_UTILS_H
