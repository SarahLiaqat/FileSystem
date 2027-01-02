#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include "FileSystem.h"

const string RED = "\033[31m", GREEN = "\033[32m", YELLOW = "\033[33m",
             BLUE = "\033[94m", MAGENTA = "\033[35m", CYAN = "\033[36m",
             WHITE = "\033[97m", RESET = "\033[0m";

void box(string text, string color) {
    stringstream ss(text);
    string line;
    vector<string> lines;
    size_t width = 40;

    while (getline(ss, line)) {
        lines.push_back(line);
        width = max(width, line.size());
    }

    string border = "+" + string(width + 2, '-') + "+";
    cout << color << border << endl;
    for (string l : lines)
        cout << "| " << l << string(width - l.size(), ' ') << " |" << endl;
    cout << border << RESET << endl;
}

int main() {
    system("");                       // turns on colors in Windows
    FileSystem fs;
    string line;

    string menu =
        "mkdir <name>      make a folder\n"
        "cd <path>         open a folder\n"
        "ls                show contents\n"
        "rm <path>         delete\n"
        "mv <from> <to>    move\n"
        "history           past commands\n"
        "pwd               show current path\n"
        "help              show this menu\n"
        "exit              quit";

    box("IN-MEMORY FILE SYSTEM", CYAN);
    box(menu, CYAN);
    while (cout << GREEN << "\nfs:" << fs.pwd() << "> " << RESET
           && getline(cin, line)) {
        stringstream ss(line);
        string cmd, a, b;
        ss >> cmd >> a >> b;

        if (cmd.empty()) continue;
        if (cmd == "exit") break;

        fs.addHistory(line);

        ostringstream out;
        streambuf* screen = cout.rdbuf(out.rdbuf());
        string color = WHITE;

        if (cmd == "mkdir")        { fs.mkdir(a);       color = GREEN; }
        else if (cmd == "cd")      { fs.cd(a);          color = BLUE; }
        else if (cmd == "ls")      { fs.ls();           color = CYAN; }
        else if (cmd == "rm")      { fs.rm(a);          color = YELLOW; }
        else if (cmd == "mv")      { fs.mv(a, b);       color = MAGENTA; }
        else if (cmd == "history") { fs.showHistory();  color = WHITE; }
        else if (cmd == "pwd")     { cout << fs.pwd(); color = WHITE; }
        else if (cmd == "help")    { cout << menu; }
        else { cout << "Unknown command. Type help."; color = RED; }

        cout.rdbuf(screen);
        string result = out.str();

        // mkdir and cd print only on error; rm and mv say "successfully"
        if ((cmd == "mkdir" || cmd == "cd") && !result.empty()) color = RED;
        if ((cmd == "rm" || cmd == "mv") &&
            result.find("successfully") == string::npos) color = RED;

        if (result.empty())
            result = (cmd == "ls") ? "(empty folder)" : "Done";
        box(result, color);
    }

    box("Goodbye!", CYAN);
    return 0;
}