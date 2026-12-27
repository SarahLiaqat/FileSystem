#include "FileSystem.h"
#include <iostream>

using namespace std;

// 1. Remove function
void FileSystem::rm(string path) {
    Node* target = resolve(path);

    if (target == nullptr) {
        cout << "Error: Path not found.\n";
        return;
    }

    // Don't allow removing root
    if (target == root) {
        cout << "Error: Cannot remove root directory.\n";
        return;
    }

    // Don't allow removing current folder or a folder above it (ancestor)
    Node* temp = current;
    while (temp != nullptr) {
        if (temp == target) {
            cout << "Error: Cannot remove current folder or its parent.\n";
            return;
        }
        temp = temp->parent;
    }

    // Remove node from its parent's children map
    Node* parent = target->parent;
    if (parent != nullptr) {
        parent->children.erase(target->name);
    }

    // Delete node (recursively deletes children via ~Node())
    delete target;
    cout << "Removed successfully.\n";
}

// 2. Move function
void FileSystem::mv(string source, string destination) {
    Node* src = resolve(source);
    Node* dest = resolve(destination);

    if (src == nullptr || dest == nullptr) {
        cout << "Error: Source or destination not found.\n";
        return;
    }

    // Don't move root
    if (src == root) {
        cout << "Error: Cannot move root directory.\n";
        return;
    }

    // Destination must be a folder
    if (!dest->isFolder) {
        cout << "Error: Destination is not a folder.\n";
        return;
    }

    // Don't allow moving a folder into itself or its subfolder
    Node* temp = dest;
    while (temp != nullptr) {
        if (temp == src) {
            cout << "Error: Cannot move folder into itself or its subfolder.\n";
            return;
        }
        temp = temp->parent;
    }

    // Don't allow overwriting a node with the same name in destination
    if (dest->children.find(src->name) != dest->children.end()) {
        cout << "Error: A file/folder with the same name already exists in destination.\n";
        return;
    }

    // Remove src from old parent's children
    Node* oldParent = src->parent;
    if (oldParent != nullptr) {
        oldParent->children.erase(src->name);
    }

    // Add src to new parent's children and update parent pointer
    dest->children[src->name] = src;
    src->parent = dest;

    cout << "Moved successfully.\n";
}
