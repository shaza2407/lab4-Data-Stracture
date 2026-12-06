#include <iostream>
using namespace std;
class Node {
public:
    int data;
    Node* right;
    Node* left;

    Node(int data) {
        this->data = data;
    }
};

class Tree {
    Node* root;
public:
    Tree() {
        root =NULL;
    }
    void add(int data) {
        Node *newNode = new Node(data);
        //first node
        if (root == NULL) {
            root = newNode;
        }
        //not first
        else {
            Node* current = root;
            Node* prev = NULL;
            while (current != NULL) {   //not empty node
                prev = current;
                if (data > current->data) {
                    current = current -> right;
                }
                else {
                    current = current->left;
                }
            }
            if (data > prev->data) {    //add to right if bigger
                prev->right = newNode;
            }
            else {                      //add to left if smaller
                prev->left = newNode;
            }
        }
    }

    bool SearchNode(int data) {
        if ( getNodeBydata(data) != NULL)
           return true;
        return false;
    }

    int Parent(int data) {
        Node* curr = getParent(data);
        if (curr == NULL) {
            return -1;
        }
        return curr->data;
    }

private:
    //helper function
    Node *getNodeBydata(int data) {
        Node* current = root;
        while (current != NULL) {
            if (data == current ->data) {
                return current;
            }
            if (data > current->data)
                current= current->right;
            else
                current = current->left;
        }
        return NULL;
    }

    Node* getParent(int data) {
        Node* current = root;
        Node* prev = NULL;
        //root node (no parent)
        if (current->data == data)
            return NULL;

        while (current != NULL) {   //not empty node
            prev = current;
            if (data > current->data) {
                current = current -> right;
            }
            else {
                current = current->left;
            }
            if (current != NULL&& current->data == data)
                return prev;
        }
        return NULL;
    }

};
int main() {
    Tree t;
    t.add(5);
    t.add(6);
    cout << t.SearchNode(100) << endl;
    cout << t.SearchNode(5) << endl;
    cout << t.Parent(11);

}