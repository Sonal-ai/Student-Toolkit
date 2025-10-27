#include "ChatbotTool.h"
#include <iostream>
using namespace std;

void ChatbotTool::run() {
    cout << "\n=== Campus Support Chatbot ===\n";
    bot.greet();
    bot.displayMemoryStatus();

    string userInput;
    while (true) {
        cout << "\nYou (e.g., 'report', 'protocols', 'exit'): ";
        getline(cin, userInput);

        string lowerInput = bot.toLowerCase(userInput);

        if (lowerInput == "exit" || lowerInput == "bye") {
            bot.farewell();
            break;
        } else if (lowerInput == "protocols") {
            bot.displayProtocols();
        } else if (lowerInput.find("report") != string::npos) {
            string symptom;
            cout << "Please describe the issue: ";
            getline(cin, symptom);
            bot.prioritizeQuery(symptom);
        } else {
            bot.respond(userInput);
        }
    }
}
