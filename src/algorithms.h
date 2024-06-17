#include <istream>
#include "vector"
#include "iostream"
#include "math.h"
#pragma once

class SAT{
public:
    virtual void initialize(std::istream &in) = 0;
    virtual bool solve() = 0;
};


