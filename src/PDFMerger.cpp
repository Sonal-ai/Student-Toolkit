#include "PDFMerger.h"
#include <iostream>
#include <sstream>
#include <filesystem>
#include <cstdlib>
#include <limits>

using namespace std;

namespace fs = filesystem;

PDF::PDF(const string &p) : path(p) {}

void PDF::selectPages(const string &range) {
    pageRanges.clear();
    stringstream ss(range);
    string token;
    while (getline(ss, token, ',')) {
        pageRanges.push_back(token);
    }
}

const string& PDF::getPath() const { return path; }
const vector<string>& PDF::getPageRanges() const { return pageRanges; }
bool PDF::isFull() const { return pageRanges.empty(); }

PDF PDF::operator+(const PDF &other) const {
    PDF result("merged_output.pdf");
    result.pageRanges = pageRanges;
    result.pageRanges.insert(result.pageRanges.end(),
                             other.pageRanges.begin(), other.pageRanges.end());
    return result;
}

void PDFMerger::run() {
    cout << "\n=== PDF Merger (Python Backend) ===\n";
    int n;
    cout << "Enter number of PDFs to merge (max " << MAX_PDFS << "): ";
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (n < 2 || n > MAX_PDFS) {
        cout << "Invalid number.\n";
        return;
    }

    vector<PDF> pdfs;
    for (int i = 0; i < n; ++i) {
        string path;
        cout << "\nEnter path for PDF " << (i + 1) << ": ";
        getline(cin, path);

        // Remove extra quotes if any
        if (!path.empty() && path.front() == '"' && path.back() == '"')
            path = path.substr(1, path.size() - 2);

        PDF pdf(path);
        char choice;
        cout << "Merge full file? (y/n): ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (tolower(choice) == 'n') {
            string range;
            cout << "Enter page ranges (e.g. 1-3,5,8-10): ";
            getline(cin, range);
            pdf.selectPages(range);
        }
        pdfs.push_back(pdf);
    }

    string outputName = "merged_output.pdf";
    cout << "Enter output filename (default merged_output.pdf): ";
    string tmp;
    getline(cin, tmp);
    if (!tmp.empty()) outputName = tmp;

    // Build Python command
    string pythonCmd = "python \"backend/pdf_merge_backend.py\" \"" + outputName + "\" ";

    for (const auto &pdf : pdfs) {
        pythonCmd += "\"" + pdf.getPath();
        if (pdf.isFull()) {
            pythonCmd += "|all\" ";
        } else {
            pythonCmd += "|";
            for (size_t i = 0; i < pdf.getPageRanges().size(); ++i) {
                pythonCmd += pdf.getPageRanges()[i];
                if (i < pdf.getPageRanges().size() - 1) pythonCmd += ",";
            }
            pythonCmd += "\" ";
        }
    }

    cout << "\nRunning command:\n" << pythonCmd << "\n";

    int result = system(pythonCmd.c_str());
    if (result == 0)
        cout << "Merge complete.\n";
    else
        cout << "Merge failed. Check paths or Python setup.\n";
}
