
#include "FileSystem.h"
#include <iostream>
#include <vector>

void FileSystem::addHistory(string command) {
    if (command.empty()) return;
    history.push(command);
}

void FileSystem::showHistory() {
    stack<string> temp = history;
    vector<string> ordered;
    while (!temp.empty()) {
        ordered.push_back(temp.top());
        temp.pop();
    }
    for (int i = static_cast<int>(ordered.size()) - 1; i >= 0; --i) {
        cout << (ordered.size() - i) << ": " << ordered[i] << "\n";
    }
}

