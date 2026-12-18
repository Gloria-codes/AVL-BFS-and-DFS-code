#include <iostream>
#include <algorithm>
using namespace std;

// Node structure for AVL Tree
struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int val) : key(val), left(nullptr), right(nullptr), height(1) {}
};

// Helper function to get height of a node
int getHeight(Node* n) {
    return (n == nullptr) ? 0 : n->height;
}

// Helper function to calculate Balance Factor (Left Height - Right Height)
int getBalanceFactor(Node* n) {
    return (n == nullptr) ? 0 : getHeight(n->left) - getHeight(n->right);
}

// Right Rotation (used for Left-Left imbalance)
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x; // New root
}

// Left Rotation (used for Right-Right imbalance)
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y; // New root
}

// Insert a new key and automatically rebalance the AVL tree
Node* insert(Node* node, int key) {
    // 1. Standard BST insertion
    if (node == nullptr)
        return new Node(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node; // Duplicate keys are not allowed

    // 2. Update height of this ancestor node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    // 3. Check balance factor to see if node became imbalanced
    int balance = getBalanceFactor(node);

    // 4. Correct the imbalance using the 4 rotation cases:

    // Case 1: Left-Left (LL)
    if (balance > 1 && key < node->left->key) {
        cout << "Imbalance detected at " << node->key << " -> Performing Right Rotation (LL)\n";
        return rightRotate(node);
    }

    // Case 2: Right-Right (RR)
    if (balance < -1 && key > node->right->key) {
        cout << "Imbalance detected at " << node->key << " -> Performing Left Rotation (RR)\n";
        return leftRotate(node);
    }

    // Case 3: Left-Right (LR)
    if (balance > 1 && key > node->left->key) {
        cout << "Imbalance detected at " << node->key << " -> Performing Left-Right Rotation (LR)\n";
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Case 4: Right-Left (RL)
    if (balance < -1 && key < node->right->key) {
        cout << "Imbalance detected at " << node->key << " -> Performing Right-Left Rotation (RL)\n";
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    // Return unchanged node pointer if already balanced
    return node;
}

// Pre-order traversal to verify tree structure
void preOrder(Node* root) {
    if (root != nullptr) {
        cout << root->key << " (BF=" << getBalanceFactor(root) << ") ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

int main() {
    Node* root = nullptr;

    // Sample elements that trigger rotations
    int elements[] = {10, 20, 30, 40, 50, 25};
    for (int val : elements) {
        cout << "Inserting " << val << "...\n";
        root = insert(root, val);
    }

    cout << "\nBalanced AVL Tree (Pre-order traversal with Balance Factors):\n";
    preOrder(root);
    cout << endl;

    return 0;
}
