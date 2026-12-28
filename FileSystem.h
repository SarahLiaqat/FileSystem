#pragma once
#include <stack>
#include "Node.h"

class FileSystem {
private:
    Node* root;
    Node* current;
    stack<string> history;

public:
    FileSystem();
    ~FileSystem();

    // Sarah
    void mkdir(string name);
    void cd(string path);
    void ls();
    string pwd();

    // Eman
    Node* resolve(string path);   // returns nullptr if not found
    void addHistory(string command);
    void showHistory();

    // Hadia
    void rm(string path);
    void mv(string source, string destination);
};
