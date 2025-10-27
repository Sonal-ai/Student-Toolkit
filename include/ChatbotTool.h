#ifndef CHATBOT_TOOL_H
#define CHATBOT_TOOL_H

#include "Tool.h"
#include <string>
#include "ChatbotCore.h"  // The chatbot code you provided will be moved here

class ChatbotTool : public Tool {
private:
    CampusSupportSystem bot;

public:
    ChatbotTool() : bot("UniAssist-Bot", "uni-student-data.txt") {}

    void run() override;
    void saveToFile(const std::string&) override {}
    void loadFromFile(const std::string&) override {}
    void deleteFile(const std::string&) override {}
};

#endif
