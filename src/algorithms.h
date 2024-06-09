#include <istream>

#pragma once

class SAT{
public:
    virtual void initialize(std::istream &in) = 0;
    virtual bool solve() = 0;
};

int SequDP(int *formula, int numc, int numl);
int SequBF(int *formula, int numc, int numl);
int SequDPLL(int *formula, int numc, int numl);

