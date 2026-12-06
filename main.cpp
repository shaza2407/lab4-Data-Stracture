#include <iostream>
#include <queue>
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
public:
    Node* root;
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

//Approach 1 (Recursive - DFS)
//depth of a node
int DepthbyDFS(Node* root, int data, int depth= 0) {
    //empty tree
    if (root == NULL)
        return -1;
    //data in the root
    if (root->data == data)
        return depth;

    int left = DepthbyDFS(root->left, data, depth + 1);
    if (left != -1)
        return left;
    return DepthbyDFS(root->right, data, depth + 1);
}

int HeightbyDFS(Node* root) {
    if (root == NULL)
        return -1;
    int left = HeightbyDFS(root->left);
    int right = HeightbyDFS(root->right);
    return 1 + max(left, right);
}

//Approach 2 (Iterative - BFS)
//depth of a node
int DepthbyBFS(Node* root, int data) {
    if (root == NULL)
        return -1;
    //node and its depth
    queue<pair<Node*, int>> q;
    q.push({root, 0});

    while (!q.empty()) {
        Node* current = q.front().first;
        int depth = q.front().second;
        q.pop();
        if (current->data == data)
            return depth;

        //increase depth by 1 in each iteration
        if (current->left != NULL)
            q.push({current->left, depth + 1});

        if (current->right != NULL)
            q.push({current->right, depth + 1});
    }
    return -1;
}
int HeightbyBFS(Node* root) {
    if (root == NULL)
        return -1;
    queue<Node*> q;
    q.push(root);
    int count = 0;
    while (!q.empty()) {
        //number of nodes in the level
        int size = q.size();
        for (int i = 0; i < size; i++) {
            Node* current = q.front();
            q.pop();
            if (current->left != NULL)
                q.push(current->left);

            if (current->right != NULL)
                q.push(current->right);
        }
        count++;
    }
    return count - 1; //#levels -1
}
int main() {
    Tree t;

    // Build the BST
    t.add(5);
    t.add(3);
    t.add(8);
    t.add(2);
    t.add(4);
    t.add(7);
    t.add(10);
    t.add(9);

    Node* root = t.root;

    cout << "===== Search =====" << endl;
    cout << "Search 4: " << t.SearchNode(4) << endl;
    cout << "Search 100: " << t.SearchNode(100) << endl;

    cout << "\n===== Parent =====" << endl;
    cout << "Parent of 4: " << t.Parent(4) << endl;
    cout << "Parent of 10: " << t.Parent(10) << endl;
    cout << "Parent of root (5): " << t.Parent(5) << endl;
    cout << "Parent of missing node (100): "
         << t.Parent(100) << endl;

    cout << "\n===== Depth =====" << endl;
    cout << "Depth of 9 using DFS: "<< DepthbyDFS(root, 9) << endl;

    cout << "Depth of 9 using BFS: "<< DepthbyBFS(root, 9) << endl;

    cout << "Depth of 100 using DFS: "<< DepthbyDFS(root, 100) << endl;

    cout << "\n===== Height =====" << endl;
    cout << "Height using DFS: "<< HeightbyDFS(root) << endl;

    cout << "Height using BFS: "<< HeightbyBFS(root) << endl;

    return 0;
}


