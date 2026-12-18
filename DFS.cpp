#include <iostream>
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

// DFS PREORDER (ROOT, LEFT, RIGHT)
void Preorder(Node* root) {

    if (root == NULL) {
        return;
    }

    cout << root->data << " ";

    Preorder(root->left);

    Preorder(root->right);
}

// DFS INORDER (LEFT, ROOT, RIGHT)
void Inorder(Node* root) {

    if (root == NULL) {
        return;
    }

    Inorder(root->left);

    cout << root->data << " ";

    Inorder(root->right);
}

// DFS POSTORDER (LEFT, RIGHT, ROOT)
void Postorder(Node* root) {

    if (root == NULL) {
        return;
    }

    Postorder(root->left);

    Postorder(root->right);

    cout << root->data << " ";
}

// Main function
int main() {

    cout << "BINARY TREE CREATION" << endl;

    Node* root = createTree();

    cout << "\nDEPTH-FIRST SEARCH" << endl;

    cout << "DFS Preorder: ";
    Preorder(root);
    cout << endl;

    cout << "DFS Inorder: ";
    Inorder(root);
    cout << endl;

    cout << "DFS Postorder: ";
    Postorder(root);
    cout << endl;

    return 0;
}
