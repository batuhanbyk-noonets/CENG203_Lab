#include "BST.h"
#include "TreeUtils.h"
#include <iostream>
using namespace std;

BST::BST()
{
    root = nullptr;
}

BST::~BST()
{
    destroy(root);                  // postorder delete of every node
}

// ============================ Q4 ============================
bool BST::insert(int value)
{
    bool inserted = false;
    root = insertInto(root, value, inserted);
    return inserted;
}

TreeNode* BST::insertInto(TreeNode* node, int value, bool& inserted)
{
    if (node == nullptr) {
        inserted = true;
        return makeNode(value);
    }
    if (value < node->data)
        node->left = insertInto(node->left, value, inserted);
    else if (value > node->data)
        node->right = insertInto(node->right, value, inserted);
    return node;
}

// ============================ Q5 ============================
bool BST::find(int value) const
{
    TreeNode* cur = root;
    while (cur != nullptr) {
        if (value == cur->data)
            return true;
        if (value < cur->data)
            cur = cur->left;
        else
            cur = cur->right;
    }
    return false;
}

bool BST::findMin(int& value) const
{
    if (root == nullptr)
        return false;
    TreeNode* cur = root;
    while (cur->left != nullptr)
        cur = cur->left;
    value = cur->data;
    return true;
}

bool BST::findMax(int& value) const
{
    if (root == nullptr)
        return false;
    TreeNode* cur = root;
    while (cur->right != nullptr)
        cur = cur->right;
    value = cur->data;
    return true;
}

// ============================ Q7 ============================
bool BST::remove(int value)
{
    bool removed = false;
    root = removeFrom(root, value, removed);
    return removed;
}

TreeNode* BST::removeFrom(TreeNode* node, int value, bool& removed)
{
    if (node == nullptr)
        return nullptr;
    if (value < node->data) {
        node->left = removeFrom(node->left, value, removed);
    }
    else if (value > node->data) {
        node->right = removeFrom(node->right, value, removed);
    }
    else if (node->left != nullptr && node->right != nullptr) {
        TreeNode* succ = node->right;
        while (succ->left != nullptr)
            succ = succ->left;
        node->data = succ->data;
        node->right = removeFrom(node->right, succ->data, removed);
    }
    else {
        TreeNode* child = (node->left != nullptr) ? node->left : node->right;
        delete node;
        removed = true;
        return child;
    }
    return node;
}

// ============================ wrappers ============================
void BST::preorder() const   { ::preorder(root); }
void BST::inorder() const    { ::inorder(root); }
void BST::postorder() const  { ::postorder(root); }
int  BST::height() const     { return ::height(root); }
bool BST::isBalanced() const { return ::isBalanced(root); }
bool BST::isEmpty() const    { return root == nullptr; }
