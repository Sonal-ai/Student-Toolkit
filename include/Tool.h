// Tool.h
#ifndef TOOL_H
#define TOOL_H
#include <string>
using namespace std;

class Tool {
public:
    virtual ~Tool() = default;

    virtual void run() = 0; // main entry point for the tool
    virtual void saveToFile(const string &path) = 0;
    virtual void loadFromFile(const string &path) = 0;
    virtual void deleteFile(const string &path) = 0;
};
#endif
