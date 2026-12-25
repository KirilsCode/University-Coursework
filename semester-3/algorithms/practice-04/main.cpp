#include <iostream>
using namespace std;

class Node {
public:
    int value;
    Node* left = nullptr;
    Node* right = nullptr;

    Node(int value) {
        this->value = value;
    }
};

Node* buildTree() {
    int value;
    cout << "Введіть значення для вставки: ";
    cin >> value;

    if (!value) {
        return nullptr;
    }

    Node* root = new Node(value);
    root->left = buildTree();
    root->right = buildTree();

    return root;
}

void printPreorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->value << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void printInorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    printInorder(root->left);
    cout << root->value << " ";
    printInorder(root->right);
}

void printPostorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->value << " ";
}

bool checkMirror(Node* a, Node* b) {
    if (a == nullptr && b == nullptr) { //and
        return true;
    }
    if (a == nullptr || b == nullptr) { //or
        return false;
    }
    if (a->value != b->value) {
        return false;
    }

    return checkMirror(a->left, b->right) && checkMirror(a->right, b->left); //and
}

bool isSymmetricTree(Node* root) {
    if (root == nullptr) {
        return true;
    }
    return checkMirror(root->left, root->right);
}

int getMaxValue(Node* root) {
    if (root == nullptr) {
        return 0;
    }
    int leftMax = getMaxValue(root->left);
    int rightMax = getMaxValue(root->right);

    int maxElement = root->value;
    if (leftMax > maxElement) maxElement = leftMax;
    if (rightMax > maxElement) maxElement = rightMax;

    return maxElement;
}

int getTreeHeight(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    int leftHeight = getTreeHeight(root->left);
    int rightHeight = getTreeHeight(root->right);

    int maxHeight;
    if (leftHeight > rightHeight) {
        maxHeight = leftHeight;
    }
    else {
        maxHeight = rightHeight;
    }

    return maxHeight + 1;
}

int main()
{
    Node* root = buildTree();

    cout << "Дерево у preorder обході: ";
    printPreorder(root);
    cout << endl << endl;

    cout << "Дерево у inorder обході: ";
    printInorder(root);
    cout << endl << endl;

    cout << "Дерево у postorder обході: ";
    printPostorder(root);
    cout << endl << endl;

    if (isSymmetricTree(root)) {
        cout << "Дерево симетричне" << endl << endl;
    }
    else {
        cout << "Дерево не симетричне" << endl << endl;
    }

    int height = getTreeHeight(root);
    cout << "Висота дерева: " << height << endl << endl;

    int max = getMaxValue(root);
    cout << "Максимальний елемент: " << max << endl << endl;
}