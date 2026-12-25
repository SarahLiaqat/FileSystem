#pragma once
#include <string>
#include <unordered_map>
using namespace std;

struct Node {
    string name;
    bool isFolder;
    Node* parent;                            // needed for cd ..
    unordered_map<string, Node*> children;   // items inside this folder

    Node(string n, bool folder, Node* p) : name(n), isFolder(folder), parent(p) {}

    ~Node() {   // deleting a folder deletes everything inside it
        for (auto& child : children) delete child.second;
    }
};
