//
// Created by ayaba on 07/12/2025.
//

#ifndef AVL_H
#define AVL_H

#include <iostream>
#include <memory>
using namespace std;

template <typename k,typename T>
struct Node {
    k key;
    shared_ptr<T> val;
    shared_ptr<Node<k,T>> left;
    shared_ptr<Node<k,T>> right;
    int height;

    Node(k key, shared_ptr<T> val) : key(key), val(val), height(1) {}
};

template <typename k,typename T>
class AVLTree {
public:
    shared_ptr<Node<k,T>> root;

    int getHeight(shared_ptr<Node<k,T>> node) {
        if (node == nullptr){
            return 0;
        }
        return node->height;
    }

    int getBalance(shared_ptr<Node<k,T>> node) {
        if (node == nullptr){
            return 0;
        }
        return getHeight(node->left) - getHeight(node->right);
    }

    int max(int a, int b) {
        if (a > b) {
            return a;
        } else {
            return b;
        }
    }

    shared_ptr<Node<k,T>> rightRotate(shared_ptr<Node<k,T>> y) {
        if (!y) {
            return nullptr;
        }
        if (!y->left) {
            return y;
        }

        shared_ptr<Node<k,T>> x = y->left;
        shared_ptr<Node<k,T>> T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }


    shared_ptr<Node<k,T>> leftRotate(shared_ptr<Node<k,T>> x) {
        if (!x) {
            return nullptr;
        }
        if (!x->right) {
            return x;
        }

        shared_ptr<Node<k,T>> y = x->right;
        shared_ptr<Node<k,T>> T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }


    shared_ptr<Node<k,T>> insert(shared_ptr<Node<k,T>> node, k key, shared_ptr<T> val) {

        if (node == nullptr) {
            return make_shared<Node<k,T>>(key, val);
        }

        if (key < node->key) {
            node->left = insert(node->left, key, val);
        } else if (key > node->key) {
            node->right = insert(node->right, key, val);
        } else {
            return node; // this node already exists
        }

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && key < node->left->key) {
            return rightRotate(node);
        }

        if (balance < -1 && key > node->right->key) {
            return leftRotate(node);
        }

        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }
    shared_ptr<Node<k,T>> minValueNode(shared_ptr<Node<k,T>> node) {
        shared_ptr<Node<k,T>> current = node;
        while (current && current->left) {
            current = current->left;
        }
        return current;
    }

    shared_ptr<Node<k,T>> deleteNode(shared_ptr<Node<k,T>> node, k key) {
        if (node == nullptr) {
            return node;
        }

        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        } else if (key > node->key) {
            node->right = deleteNode(node->right, key);
        } else {
            if (!node->left || !node->right) {
                if (node->left) {
                    node = node->left;
                } else {
                    node = node->right;
                }
            } else {
                shared_ptr<Node<k,T>> temp = minValueNode(node->right);
                node->key = temp->key;
                node->val = temp->val;
                node->right = deleteNode(node->right, temp->key);
            }
        }

        if (node == nullptr) {
            return node;
        }

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0) {
            return rightRotate(node);
        }

        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0) {
            return leftRotate(node);
        }

        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    bool search(shared_ptr<Node<k,T>> node, k key) {
        if (!node) {
            return false;
        }
        if (key == node->key) {
            return true;
        }
        if (key < node->key) {
            return search(node->left, key);
        } else {
            return search(node->right, key);
        }
    }

    std::shared_ptr<T> getValuePtr(shared_ptr<Node<k,T>> node, k key) {
        if (!node) {
            return nullptr;
        }

        if (key == node->key) {

            return node->val;
        }

        if (key < node->key) {
            return getValuePtr(node->left, key);
        } else {
            return getValuePtr(node->right, key);
        }
    }





public:
    AVLTree() {
        root = nullptr;
    }
    ~AVLTree(){
        root = nullptr;
    }

    AVLTree(shared_ptr<Node<k, T>> rootNode) : root(rootNode){}

    void insert(k key, shared_ptr<T> val) {
        root = insert(root, key, val);
    }

    void remove(k key) {
        root = deleteNode(root, key);
    }

    bool contains(k key) {
        return search(root, key);
    }


    std::shared_ptr<T> getValuePtr(k key) {
        return getValuePtr(root, key);
    }




};


#endif //AVL_H
