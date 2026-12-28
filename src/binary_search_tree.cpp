#include "project/binary_search_tree.h"

#include <algorithm>
#include <stdexcept>

BinarySearchTree::BinarySearchTree() : root_(nullptr), size_(0) {}

BinarySearchTree::~BinarySearchTree() {
    deleteSubtree(root_);
}

void BinarySearchTree::deleteSubtree(TreeNode* node) {
    if (node == nullptr) {
        return;
    }

    deleteSubtree(node->left);
    deleteSubtree(node->right);
    delete node;
}

bool BinarySearchTree::insert(int value) {
    //empty BST
    TreeNode* insertNode = new TreeNode(value, nullptr, nullptr);
    if(root_ == nullptr){
        root_ = insertNode;
        size_ ++;
        return true;
    }

    //traverse BST
    TreeNode* iterator = root_;
    while(iterator != nullptr){
        if(iterator->value > value){
            if(iterator->left != nullptr){
                iterator = iterator->left;
            }
            else{
                iterator->left = insertNode;
                size_++;
                return true;
            }
        }
        else if(iterator->value < value){
            if(iterator->right != nullptr){
                iterator = iterator->right;
            }
            else{
                iterator->right = insertNode;
                size_++;
                return true;
            }   
        }
        else{
            delete insertNode;
            return false;
        }
    }
    
    return false;
}

bool BinarySearchTree::remove(int value) {
    
    //empty BST
    if(root_ == nullptr){
        return false;
    }

    //traverse BST
    TreeNode* iterator = root_;
    TreeNode* parent = iterator;
    while(iterator->value != value){
        if(value > iterator->value){
            if(iterator->right != nullptr){
                parent = iterator;
                iterator = iterator->right; 
            }
            else{
                return false;
            }
        }
            
        else if(value < iterator->value){
            if(iterator->left != nullptr){
                parent = iterator;
                iterator = iterator->left;
            }
            else{
                return false;
            }
        }
    }

    //found node to remove

    // Root with no children
    if (iterator == root_ && iterator->left == nullptr && iterator->right == nullptr) {
        delete root_;
        root_ = nullptr;
    }

    // Root with one child
    else if (iterator == root_ && (iterator->left == nullptr || iterator->right == nullptr)) {
        TreeNode* child = nullptr;
        if(iterator->left != nullptr){
            child = iterator->left;
        }
        else{
            child = iterator->right;
        }
        delete root_;
        root_ = child;
    }

    //two children
    else if(iterator->left != nullptr && iterator->right != nullptr){
        //find inorder successor
        TreeNode* inOrderSuccessor = iterator;
        TreeNode* inOrderSuccessorParent = iterator;
        inOrderSuccessor = inOrderSuccessor->right;
        while(inOrderSuccessor->left != nullptr){
            inOrderSuccessorParent = inOrderSuccessor;
            inOrderSuccessor = inOrderSuccessor->left;
        }

        iterator->value = inOrderSuccessor->value;

        if(inOrderSuccessorParent->left == inOrderSuccessor){
            inOrderSuccessorParent->left = inOrderSuccessor->right;
        }
        else{
            inOrderSuccessorParent->right = inOrderSuccessor->right;
        }
        delete inOrderSuccessor;
    }

    //one children
    else if(iterator->left != nullptr || iterator->right != nullptr){
        if(iterator->left != nullptr){
            if(parent->left == iterator){
                parent->left = iterator->left;
            }
            else{
                parent->right = iterator->left;
            }
            delete iterator;
        }
        else{
            if(parent->left == iterator){
                parent->left = iterator->right;
            }
            else{
                parent->right = iterator->right;
            }
            delete iterator;
        }
    }

    //no childrenn
    else{
        if(parent->left == iterator){
            parent->left = nullptr;
        }
        else{
            parent->right = nullptr;
        }
        delete iterator;
    }

    size_ --;
    return true;            
}

bool BinarySearchTree::search(int value) const {
   TreeNode* iteratorNode = root_;
   while(iteratorNode != nullptr){
        if(iteratorNode->value < value){
            iteratorNode = iteratorNode->right;
        }
        else if(iteratorNode->value > value){
            iteratorNode = iteratorNode->left;
        }
        else{
            return true;
        }
    }

    return false;
}

bool BinarySearchTree::contains(int value) const {
    return search(value);
}

bool BinarySearchTree::empty() const noexcept {
    return size_ == 0;
}

std::size_t BinarySearchTree::size() const noexcept {
    return size_;
}

int BinarySearchTree::height() const {
    return heightRecursive(root_);
}

std::vector<int> BinarySearchTree::inorderTraversal() const {
    std::vector<int> result;
    inorderRecursive(root_, result);
    return result;
}

std::vector<int> BinarySearchTree::preorderTraversal() const {
    std::vector<int> result;
    preorderRecursive(root_, result);
    return result;
}

std::vector<int> BinarySearchTree::postorderTraversal() const {
    std::vector<int> result;
    postorderRecursive(root_, result);
    return result;
}

int BinarySearchTree::minimum() const {
    if (empty()) {
        throw std::logic_error("BST is empty");
    }
    return minimumRecursive(root_);
}

int BinarySearchTree::maximum() const {
    if (empty()) {
        throw std::logic_error("BST is empty");
    }
    return maximumRecursive(root_);
}

TreeNode* BinarySearchTree::insertRecursive(TreeNode* node, int value) {
    if(node == nullptr){
        TreeNode* insertNode = new TreeNode(value);
        size_++;
        return insertNode;
    }
    if(value > node->value){
        node->right = insertRecursive(node->right, value);
        return node;
    }
    if(value < node->value){
        node->left = insertRecursive(node->left, value);
        return node;
    }
    //value == node->value
    else{
        return node;
    }
}

TreeNode* BinarySearchTree::removeRecursive(TreeNode* node, int value) {
    //base case
    if(node == nullptr){
        return node;
    }

    if(value > node->value){
        node->right = removeRecursive(node->right, value);
        return node;
    }
    if(value < node->value){
        node->left = removeRecursive(node->left, value);
        return node;
    }

    //value == node->value
    else{
        //2 children
        if(node->left != nullptr && node->right != nullptr){

            //find inorder successor
            TreeNode* inOrderSuccessor = node;
            inOrderSuccessor = inOrderSuccessor->right;
            while(inOrderSuccessor->left != nullptr){
                inOrderSuccessor = inOrderSuccessor->left;
            }
            node->value = inOrderSuccessor->value;
            
            node->right = removeRecursive(node->right, inOrderSuccessor->value);

            //size_ is decremented by either one no no child case from the above recursive call.
            return node;
        }

        //1 child
        else if(node->left != nullptr || node->right != nullptr){
            TreeNode* temp = nullptr;

            if(node->left != nullptr){
                temp = node->left;
            }
            else{
                temp = node->right;
            }

            delete node;
            size_--;
            return temp;
        }

        //0 child
        else{
            delete node;
            size_--;
            return nullptr;
        }



    }
}

bool BinarySearchTree::searchRecursive(const TreeNode* node, int value) const {
    if(node == nullptr){
        return false;
    }
    if(node->value == value){
        return true;
    }
    if(value > node->value){
        return searchRecursive(node->right, value);
    }
    if(value < node->value){
        return searchRecursive(node->left, value);
    }
    return false;
}

void BinarySearchTree::inorderRecursive(const TreeNode* node, std::vector<int>& result) const {
    if(node == nullptr){
        return;
    }
    else{
        inorderRecursive(node->left, result);
        result.push_back(node->value);
        inorderRecursive(node->right, result);
    }
}

void BinarySearchTree::preorderRecursive(const TreeNode* node, std::vector<int>& result) const {
    if(node == nullptr){
        return;
    }
    else{
        result.push_back(node->value);
        preorderRecursive(node->left, result);
        preorderRecursive(node->right, result);
    }
}

void BinarySearchTree::postorderRecursive(const TreeNode* node, std::vector<int>& result) const {
    if(node == nullptr){
        return;
    }
    else{
        postorderRecursive(node->left, result);
        postorderRecursive(node->right, result);
        result.push_back(node->value);
    }
}

int BinarySearchTree::heightRecursive(const TreeNode* node) const {
    int height = 0;
    if(node == nullptr){
        return 0;
    }
    else{
        height = std::max(heightRecursive(node->left), heightRecursive(node->right));
    }
    return 1 + height;
}

int BinarySearchTree::minimumRecursive(const TreeNode* node) const {
    if(node->left == nullptr){
        return node->value;
    }
    else{
        return minimumRecursive(node->left);
    }
}

int BinarySearchTree::maximumRecursive(const TreeNode* node) const {
    if(node->right == nullptr){
        return node->value;
    }
    else{
        return maximumRecursive(node->right);
    }
}
