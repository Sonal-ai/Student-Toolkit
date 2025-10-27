#ifndef PDF_MERGER_H
#define PDF_MERGER_H

#include "Tool.h"
#include <string>
#include <vector>

class PDF {
private:
    std::string path;
    std::vector<std::string> pageRanges; // textual (e.g. "1-5", "10-13")

public:
    PDF(const std::string &p = "");
    void selectPages(const std::string &range);
    const std::string& getPath() const;
    const std::vector<std::string>& getPageRanges() const;
    bool isFull() const;

    PDF operator+(const PDF &other) const;
};

class PDFMerger : public Tool {
private:
    static const int MAX_PDFS = 20;
    void mergeUsingCLI(const std::vector<PDF> &pdfs, const std::string &outputFile);
    void showSummary(const std::vector<PDF> &pdfs);

public:
    void run() override;
    void saveToFile(const std::string&) override {}
    void loadFromFile(const std::string&) override {}
    void deleteFile(const std::string&) override {}
};

#endif
