#include "FileSystem.h"
#include <sstream>

Node* FileSystem::resolve(string path) {
    if (path.empty()) return nullptr;

    Node* curr = (path[0] == '/') ? root : current;
    if (curr == nullptr) return nullptr;

    stringstream ss(path);
    string part;

    while (getline(ss, part, '/')) {
        if (part.empty() || part == ".") continue;

        if (part == "..") {
            if (curr->parent != nullptr) curr = curr->parent;
            continue;
        }

        if (!curr->isFolder) return nullptr;

        auto it = curr->children.find(part);
        if (it == curr->children.end()) return nullptr;
        curr = it->second;
    }

    return curr;
}
