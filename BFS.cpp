#include <iostream>
#include <queue>
using namespace std;

// Structure for creating a tree node
struct Node {
    int data;
    Node* left;
    Node* right;
};

// Function to create a new node
Node* createNode(int value) {
    Node* newNode = new Node();

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Function to create a binary tree
Node* createTree() {
    int value;

    cout << "Enter node value (-1 for no node): ";
    cin >> value;

    if (value == -1) {
        return NULL;
    }

    Node* root = createNode(value);

    cout << "Enter left child of " << value << endl;
    root->left = createTree();

    cout << "Enter right child of " << value << endl;
    root->right = createTree();

    return root;
}

// Breadth-First Search implementation
void BFS(Node* root) {

    if (root == NULL) {
        cout << "Tree is empty." << endl;
        return;
    }

    queue<Node*> q;

    q.push(root);

    cout << "BFS Traversal: ";

    while (!q.empty()) {

        Node* current = q.front();
        q.pop();

        cout << current->data << " ";

        if (current->left != NULL) {
            q.push(current->left);
        }

        if (current->right != NULL) {
            q.push(current->right);
        }
    }

    cout << endl;
}

// Main function
int main() {

    cout << "BINARY TREE CREATION" << endl;

    Node* root = createTree();

    cout << "\nBREADTH-FIRST SEARCH" << endl;

    BFS(root);

    return 0;
}
