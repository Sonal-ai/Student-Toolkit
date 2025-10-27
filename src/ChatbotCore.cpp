#include "ChatbotCore.h"

// 🧠 Campus Support Chatbot - Implementation

using namespace std;

// 🔹 Utility Functions

string severityToString(Severity s)
{
    switch (s)
    {
    case Severity::LOW:
        return "LOW (General Query)";
    case Severity::MEDIUM:
        return "MEDIUM (Non-Urgent Service)";
    case Severity::HIGH:
        return "HIGH (Urgent Assistance)";
    case Severity::EMERGENCY:
        return "EMERGENCY (Immediate Safety Risk)";
    default:
        return "UNKNOWN";
    }
}

string getReportingContact(Severity s)
{
    switch (s)
    {
    case Severity::LOW:
        return "Reply from bot, or submit ticket to Student Services.";
    case Severity::MEDIUM:
        return "Email student_services@uni.edu for follow-up.";
    case Severity::HIGH:
        return "Call Campus Security non-emergency line: (555) 123-4000.";
    case Severity::EMERGENCY:
        return "CALL 911 or Campus Police EMERGENCY line: (555) 123-9999.";
    default:
        return "Consult the official Student Handbook for contact details.";
    }
}

// 🔹 Exception Classes

ChatbotException::ChatbotException(const string &msg) : message("Chatbot Error: " + msg) {}
const char *ChatbotException::what() const noexcept { return message.c_str(); }
ChatbotException::~ChatbotException() noexcept {}

MemoryFullException::MemoryFullException()
    : ChatbotException("The bot's memory capacity has been reached.") {}

FileIOException::FileIOException(const string &file)
    : ChatbotException("Failed to access data file: " + file) {}

    // 🔹 StudentKnowledge Base Class

string StudentKnowledge::getSeverityString() const
{
    return severityToString(severity);
}

// 🔹 FAQResponse Class

FAQResponse::FAQResponse(const string &k, const string &r)
{
    keyword = k;
    answerText = r;
    severity = Severity::LOW;
}

void FAQResponse::displayResponse(const string &userInput) const
{
    cout << "[FAQ Answer] " << answerText << endl;
}

void FAQResponse::save(ofstream &os) const
{
    os << "TYPE:FAQ" << endl;
    os << keyword << endl;
    os << answerText << endl;
}

// 🔹 IncidentReport Class

IncidentReport::IncidentReport(const string &k, const string &type, const string &instr, Severity s)
{
    keyword = k;
    incidentType = type;
    initialInstruction = instr;
    severity = s;
}

void IncidentReport::displayResponse(const string &userInput) const
{
    cout << "\n=======================================================" << endl;
    cout << "|             INCIDENT REPORT - PROTOCOL              |" << endl;
    cout << "=======================================================" << endl;
    cout << "  Issue Type:   " << incidentType << endl;
    cout << "  Severity:     " << severityToString(severity) << endl;
    cout << "  First Step:   " << initialInstruction << endl;
    cout << "  Reporting:    " << getReportingContact(severity) << endl;
    cout << "=======================================================\n"
         << endl;
}

void IncidentReport::save(ofstream &os) const
{
    os << "TYPE:INCIDENT" << endl;
    os << keyword << endl;
    os << incidentType << endl;
    os << initialInstruction << endl;
    os << (int)severity << endl;
}

// 🔹 Template Class (ResponseContainer)

template <typename T1, typename T2>
ResponseContainer<T1, T2>::ResponseContainer(T1 k, T2 ptr)
    : keyword(k), knowledgePtr(std::move(ptr)) {}

template <typename T1, typename T2>
ResponseContainer<T1, T2>::ResponseContainer(ResponseContainer &&other) noexcept
    : keyword(std::move(other.keyword)), knowledgePtr(std::move(other.knowledgePtr)) {}

template <typename T1, typename T2>
ResponseContainer<T1, T2> &ResponseContainer<T1, T2>::operator=(ResponseContainer &&other) noexcept
{
    if (this != &other)
    {
        keyword = std::move(other.keyword);
        knowledgePtr = std::move(other.knowledgePtr);
    }
    return *this;
}

template <typename T1, typename T2>
T1 ResponseContainer<T1, T2>::getKeyword() const
{
    return keyword;
}

template <typename T1, typename T2>
const StudentKnowledge *ResponseContainer<T1, T2>::getKnowledgeEntry() const
{
    return knowledgePtr.get();
}

template <typename T1, typename T2>
void ResponseContainer<T1, T2>::respondTo(const string &userInput) const
{
    if (knowledgePtr)
    {
        knowledgePtr->displayResponse(userInput);
    }
}

// Explicit template instantiation (important!)
template class ResponseContainer<string, unique_ptr<StudentKnowledge>>;

// 🔹 Chatbot Base Class

Chatbot::Chatbot(string botName, string file) : name(botName), filename(file)
{
    try
    {
        loadResponses();
    }
    catch (const FileIOException &e)
    {
        cerr << e.what() << " Starting with empty memory." << endl;
    }
}

Chatbot::~Chatbot() {}

void Chatbot::greet()
{
    cout << "--- Hi! I'm " << name << ". The General Student Assistant. ---" << endl;
    cout << "How can I help you today? (Ask about hours, tuition, or report an incident)" << endl;
}

void Chatbot::farewell() const
{
    cout << "--- Goodbye! Remember to stay safe on campus. ---" << endl;
}

void Chatbot::displayMemoryStatus() const
{
    cout << "[SYSTEM] Knowledge base size: " << responses.size() << "/" << MAX_CAPACITY << endl;
}

string Chatbot::toLowerCase(string str)
{
    for (char &c : str)
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    return str;
}

Severity Chatbot::intToSeverity(int s) const
{
    if (s >= (int)Severity::LOW && s <= (int)Severity::EMERGENCY)
        return static_cast<Severity>(s);
    return Severity::UNKNOWN;
}

void Chatbot::respond(string userInput)
{
    string lowerInput = toLowerCase(userInput);
    bool found = false;

    sort(responses.begin(), responses.end(),
         [](const ChatResponse &a, const ChatResponse &b)
         {
             return a.getKnowledgeEntry()->getKeyword().length() >
                    b.getKnowledgeEntry()->getKeyword().length();
         });

    for (const auto &resp : responses)
    {
        if (lowerInput.find(resp.getKnowledgeEntry()->getKeyword()) != string::npos)
        {
            resp.respondTo(userInput);
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "I don't have a direct answer for that. Can you teach me a response?" << endl;
        promptForLearning();
    }
}

void Chatbot::promptForLearning()
{
    string keyword, response;
    cout << "Enter keyword: ";
    getline(cin, keyword);
    cout << "Enter answer: ";
    getline(cin, response);
    learnFAQ(keyword, response);
}

void Chatbot::learnFAQ(const string &keyword, const string &response)
{
    if (responses.size() >= MAX_CAPACITY)
        throw MemoryFullException();

    string lowerKeyword = toLowerCase(keyword);
    responses.emplace_back(lowerKeyword, make_unique<FAQResponse>(lowerKeyword, response));
    saveResponses();
    cout << "[INFO] Learned FAQ: " << lowerKeyword << endl;
}

void Chatbot::learnIncident(const string &keyword, const string &type,
                            const string &instr, Severity s)
{
    if (responses.size() >= MAX_CAPACITY)
        throw MemoryFullException();

    string lowerKeyword = toLowerCase(keyword);
    responses.emplace_back(lowerKeyword,
                           make_unique<IncidentReport>(lowerKeyword, type, instr, s));
    saveResponses();
    cout << "[INFO] Learned new Incident Protocol for: " << lowerKeyword << endl;
}

void Chatbot::loadResponses()
{
    ifstream infile(filename);
    if (!infile.is_open())
        throw FileIOException(filename);

    string line;
    while (getline(infile, line))
    {
        if (line.substr(0, 5) == "TYPE:")
        {
            string type = line.substr(5);
            string keyword;

            if (type == "FAQ")
            {
                string response;
                if (getline(infile, keyword) && getline(infile, response))
                {
                    responses.emplace_back(toLowerCase(keyword),
                                           make_unique<FAQResponse>(toLowerCase(keyword), response));
                }
            }
            else if (type == "INCIDENT")
            {
                string incidentType, instruction, sevStr;
                if (getline(infile, keyword) && getline(infile, incidentType) &&
                    getline(infile, instruction) && getline(infile, sevStr))
                {
                    try
                    {
                        int s = stoi(sevStr);
                        Severity sev = intToSeverity(s);
                        responses.emplace_back(toLowerCase(keyword),
                                               make_unique<IncidentReport>(toLowerCase(keyword),
                                                                           incidentType, instruction, sev));
                    }
                    catch (...)
                    {
                        cerr << "[LOAD ERROR] Invalid severity for: " << keyword << endl;
                    }
                }
            }
        }
    }

    infile.close();
    cout << "[SYSTEM] Loaded " << responses.size() << " entries from " << filename << "." << endl;
}

void Chatbot::saveResponses()
{
    ofstream outfile(filename, ios::trunc);
    if (!outfile.is_open())
        throw FileIOException(filename);

    for (const auto &resp : responses)
        resp.getKnowledgeEntry()->save(outfile);

    outfile.close();
}

// 🔹 Derived Classes

StudentServicesBot::StudentServicesBot(string botName, string file)
    : Chatbot(botName, file)
{
    if (responses.empty())
    {
        learnFAQ("tuition fee", "Tuition fees are due on the 15th of every month.");
        learnFAQ("office hours", "Office hours are from 9:00 AM to 4:00 PM, Mon-Fri.");
        learnFAQ("enrollment", "Course enrollment opens on October 25th.");
        learnFAQ("student life", "Visit the Student Union for clubs and events.");
    }
}

void StudentServicesBot::displayCoreServices() const
{
    cout << "[SERVICES] We can assist with Academics, Fees, Enrollment, and Reports." << endl;
}

void StudentServicesBot::greet()
{
    cout << "--- Hello! Welcome to the Student Services Portal. ---" << endl;
    cout << "I'm " << name << ", ready to answer your questions." << endl;
}

// ------------------------------------------------------------

ReportingBot::ReportingBot(string botName, string file)
    : StudentServicesBot(botName, file)
{
    if (responses.size() <= 4)
    {
        learnIncident("lost id", "Lost Property/ID", "Check the Lost & Found webpage.", Severity::LOW);
        learnIncident("loud party", "Noise Complaint", "Document details before calling non-emergency line.", Severity::MEDIUM);
        learnIncident("suspicious person", "Suspicious Activity", "Do not approach; call Security immediately.", Severity::HIGH);
        learnIncident("fire", "Fire/Safety Threat", "Evacuate immediately and call emergency services.", Severity::EMERGENCY);
    }

    incidentClassifier["lost"] = Severity::LOW;
    incidentClassifier["noise"] = Severity::MEDIUM;
    incidentClassifier["suspicious"] = Severity::HIGH;
    incidentClassifier["fire"] = Severity::EMERGENCY;
    incidentClassifier["theft"] = Severity::MEDIUM;
}

void ReportingBot::prioritizeQuery(const string &query)
{
    string lower = toLowerCase(query);
    Severity maxSeverity = Severity::LOW;

    for (const auto &pair : incidentClassifier)
        if (lower.find(pair.first) != string::npos && pair.second > maxSeverity)
            maxSeverity = pair.second;

    cout << "\n[PRIORITY ASSESSMENT]\n";
    cout << "Query: " << query << endl;
    cout << "Severity: " << severityToString(maxSeverity) << endl;
    cout << "Action: " << getReportingContact(maxSeverity) << endl;
    if (maxSeverity == Severity::EMERGENCY)
        cout << "!!! EMERGENCY ALERT: Contact security NOW !!!" << endl;
}

string ReportingBot::toLowerCase(string str)
{
    for (char &c : str)
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    return str;
}

// ------------------------------------------------------------

CampusSupportSystem::CampusSupportSystem(string botName, string file)
    : ReportingBot(botName, file) {}

void CampusSupportSystem::greet()
{
    cout << "\n=======================================================" << endl;
    cout << "   Welcome to Campus Central Support System (" << name << ")" << endl;
    cout << "=======================================================" << endl;
    cout << "I can answer FAQs and handle incident reports." << endl;
}

void CampusSupportSystem::displayProtocols() const
{
    cout << "\n--- KNOWN INCIDENT PROTOCOLS ---" << endl;
    for (const auto &resp : responses)
    {
        if (dynamic_cast<const IncidentReport *>(resp.getKnowledgeEntry()))
        {
            cout << "Keyword: " << resp.getKeyword() << endl;
            cout << "Severity: " << resp.getKnowledgeEntry()->getSeverityString() << endl;
            cout << "Reporting: " << getReportingContact(resp.getKnowledgeEntry()->getSeverity()) << endl;
            cout << "---" << endl;
        }
    }
}
