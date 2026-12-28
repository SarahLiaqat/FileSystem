#include <iostream>
#include "FileSystem.h"

FileSystem::FileSystem() {
    root = new Node("/", true, nullptr);
    current = root;
}

FileSystem::~FileSystem() {
    delete root;
}

void FileSystem::mkdir(string name) {
    if (name.empty() || name == "." || name == ".." || name.find('/') != string::npos) {
        cout << "Invalid name" << endl;
        return;
    }
    if (current->children.count(name)) {
        cout << name << " already exists" << endl;
        return;
    }
    current->children[name] = new Node(name, true, current);
}

void FileSystem::cd(string path) {
    Node* target = resolve(path);          // Eman's function
    if (target == nullptr || !target->isFolder) {
        cout << "Folder not found" << endl;
        return;
    }
    current = target;
}

void FileSystem::ls() {
    for (auto& child : current->children) {
        cout << child.first;
        if (child.second->isFolder) cout << "/";
        cout << endl;
    }
}
string FileSystem::pwd() {
    if (current == root) return "/";

    string path = "";
    for (Node* n = current; n != root; n = n->parent)   // chalte jao upar
        path = "/" + n->name + path;
    return path;
}