#ifndef GPA_CALCULATOR_H
#define GPA_CALCULATOR_H

#include "Tool.h"
#include <string>
#include <vector>
using namespace std;

class GpaCalculator : public Tool {
public:
    void run() override;
    void saveToFile(const string&) override {}
    void loadFromFile(const string&) override {}
    void deleteFile(const string&) override {}

private:
    void calcSGPA();
    void calcCGPA();
    int gradeToPoint(const string &grade);
};

#endif
