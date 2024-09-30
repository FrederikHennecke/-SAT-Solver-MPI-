#include <istream>
#include "vector"
#include <algorithm>
#include "iostream"
#include <cmath>
#include <random>
#include <chrono>
#include <map>
#include <array>
#pragma once

class SAT{
public:
    virtual void initialize(std::istream &in) = 0;
    virtual bool solve() = 0;
};


