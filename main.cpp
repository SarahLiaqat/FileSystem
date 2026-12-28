#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include "FileSystem.h"

void box(string text) {
    stringstream ss(text);
    string line;
    vector<string> lines;
    size_t width = 40;

    while (getline(ss, line)) {
        lines.push_back(line);
        width = max(width, line.size());
    }

    string border = "+" + string(width + 2, '-') + "+";
    cout << border << endl;
    for (string l : lines)
        cout << "| " << l << string(width - l.size(), ' ') << " |" << endl;
    cout << border << endl;
}

int main() {
    FileSystem fs;
    string line;

    string menu =
        "mkdir <name>      make a folder\n"
        "cd <path>         open a folder\n"
        "ls                show contents\n"
        "rm <path>         delete\n"
        "mv <from> <to>    move\n"
        "history           past commands\n"
        "help              show this menu\n"
        "exit              quit";

    box("IN-MEMORY FILE SYSTEM");
    box(menu);

    while (cout << "\nfs:" << fs.pwd() << "> " && getline(cin, line)) {
        stringstream ss(line);
        string cmd, a, b;
        ss >> cmd >> a >> b;

        if (cmd.empty()) continue;
        if (cmd == "exit") break;

        fs.addHistory(line);

        ostringstream out;
        streambuf* screen = cout.rdbuf(out.rdbuf());

        if (cmd == "mkdir") fs.mkdir(a);
        else if (cmd == "cd") fs.cd(a);
        else if (cmd == "ls") fs.ls();
        else if (cmd == "rm") fs.rm(a);
        else if (cmd == "mv") fs.mv(a, b);
        else if (cmd == "history") fs.showHistory();
        else if (cmd == "help") cout << menu;
        else cout << "Unknown command. Type help.";

        cout.rdbuf(screen);

        string result = out.str();
        if (result.empty())
            result = (cmd == "ls") ? "(empty folder)" : "Done";
        box(result);
    }

    box("Goodbye!");
    return 0;
}