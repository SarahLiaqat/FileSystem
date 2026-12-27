#include <iostream>
#include <sstream>
#include "FileSystem.h"

int main() {
    FileSystem fs;
    string line;

    while (cout << "> " && getline(cin, line)) {
        stringstream ss(line);
        string cmd, a, b;
        ss >> cmd >> a >> b;       // command and up to two arguments

        if (cmd.empty()) continue;
        if (cmd == "exit") break;

        fs.addHistory(line);

        if (cmd == "mkdir") fs.mkdir(a);
        else if (cmd == "cd") fs.cd(a);
        else if (cmd == "ls") fs.ls();
        else if (cmd == "rm") fs.rm(a);
        else if (cmd == "mv") fs.mv(a, b);
        else if (cmd == "history") fs.showHistory();
        else cout << "Unknown command" << endl;
    }
    return 0;
}