#ifndef CHATBOT_CORE_H
#define CHATBOT_CORE_H

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <memory>
#include <algorithm>
#include <map>
#include <iomanip>
#include <exception>

using namespace std;

// Priority or severity of a student issue
enum class Severity
{
    LOW,
    MEDIUM,
    HIGH,
    EMERGENCY,
    UNKNOWN
};

// Convert severity to string
string severityToString(Severity s);

// Get appropriate contact/instruction based on severity
string getReportingContact(Severity s);

// 🧩 Exception Classes (Encapsulation / Robustness)

class ChatbotException : public exception
{
private:
    string message;

public:
    ChatbotException(const string &msg);
    const char *what() const noexcept;
    virtual ~ChatbotException() noexcept;
};

class MemoryFullException : public ChatbotException
{
public:
    MemoryFullException();
};

class FileIOException : public ChatbotException
{
public:
    FileIOException(const std::string &file);
};

// 🧩 Abstract Base Class for Knowledge Entries

class StudentKnowledge
{
protected:
    std::string keyword;
    Severity severity;

public:
    virtual void displayResponse(const std::string &userInput) const = 0;
    virtual std::string getKeyword() const { return keyword; }
    virtual void save(std::ofstream &os) const = 0;
    virtual ~StudentKnowledge() {}
    Severity getSeverity() const { return severity; }
    string getSeverityString() const;
};

// 🧩 Derived Classes for Responses

class FAQResponse : public StudentKnowledge
{
private:
    string answerText;

public:
    FAQResponse(const string &k, const string &r);
    void displayResponse(const string &userInput) const override;
    void save(ofstream &os) const override;
};

class IncidentReport : public StudentKnowledge
{
private:
    string incidentType;
    string initialInstruction;

public:
    IncidentReport(const string &k, const string &type, const string &instr, Severity s);
    void displayResponse(const string &userInput) const override;
    void save(ofstream &os) const override;
};

// 🧩 Template for Response Container (Composition) 

template <typename T1, typename T2>
class ResponseContainer
{
private:
    T1 keyword;
    T2 knowledgePtr;

public:
    ResponseContainer(T1 k, T2 ptr);
    ResponseContainer(const ResponseContainer &) = delete;
    ResponseContainer &operator=(const ResponseContainer &) = delete;
    ResponseContainer(ResponseContainer &&other) noexcept;
    ResponseContainer &operator=(ResponseContainer &&other) noexcept;

    T1 getKeyword() const;
    const StudentKnowledge *getKnowledgeEntry() const;
    void respondTo(const std::string &userInput) const;
};

// Type alias for convenience
using ChatResponse = ResponseContainer<string, unique_ptr<StudentKnowledge>>;

// 🧩 Core Chatbot Base Class

class Chatbot
{
protected:
    string name;
    string filename;
    vector<ChatResponse> responses;
    static const size_t MAX_CAPACITY = 200;

    string toLowerCase(string str);
    Severity intToSeverity(int s) const;

public:
    Chatbot(string botName, string file);
    virtual ~Chatbot();
    virtual void greet();
    void farewell() const;
    void displayMemoryStatus() const;
    void respond(string userInput);
    void promptForLearning();

    void learnFAQ(const string &keyword, const string &response);
    void learnIncident(const string &keyword, const string &type,
                       const string &instr, Severity s);

    void loadResponses();
    void saveResponses();
};

// 🧩 Derived Bot Classes (Inheritance Hierarchy)

// Level 1: Student Services Bot
class StudentServicesBot : public Chatbot
{
public:
    StudentServicesBot(std::string botName, std::string file);
    void displayCoreServices() const;
    void greet() override;
};

// Level 2: Reporting Bot (adds severity classification)
class ReportingBot : public StudentServicesBot
{
private:
    std::map<std::string, Severity> incidentClassifier;

public:
    ReportingBot(std::string botName, std::string file);
    virtual void prioritizeQuery(const std::string &query);
    std::string toLowerCase(std::string str);
};

// Level 3: Campus Support System (final integrated bot)
class CampusSupportSystem : public ReportingBot
{
public:
    CampusSupportSystem(std::string botName, std::string file);
    void greet() override;
    void displayProtocols() const;
};

#endif // CHATBOT_CORE_H
