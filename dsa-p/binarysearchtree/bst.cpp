#include <iostream>
#include <stack>
#include <queue>
using namespace std;

class Node {
public:
    int data;
    Node* lChild;
    Node* rChild;

    Node(int val) {
        data = val;
        lChild = nullptr;
        rChild = nullptr;
    }
};

class Bst {
    private:
        Node* root;

        // -------------------------
        // Private helper functions
        // -------------------------
        Node* insert(Node* node, int value) {  
            if (node == nullptr) {
                return new Node(value);
            }
            if (value < node->data ) {
                node->lChild =  insert(node->lChild, value);
            } else {
                node->rChild = insert(node->rChild, value);
            }
            return node;
        };

            Node* remove(Node* node, int value) {
                if (node == nullptr) return node;

                if (value < node->data) {
                    node->lChild = remove(node->lChild, value);
                } 
                else if (value > node->data) {
                    node->rChild = remove(node->rChild, value);
                } 
                else {
                    // Case 1: No child
                    if (node->lChild == nullptr && node->rChild == nullptr) {
                        delete node;
                        node = nullptr;
                    } 
                    // Case 2: One child
                    else if (node->lChild == nullptr) {
                        Node* temp = node;
                        node = node->rChild;
                        delete temp;
                    } 
                    else if (node->rChild == nullptr) {
                        Node* temp = node;
                        node = node->lChild;
                        delete temp;
                    } 
                    // Case 3: Two children
                    else {
                        Node* temp = findMin(node->rChild);
                        node->data = temp->data;
                        node->rChild = remove(node->rChild, temp->data);
                    }
                }
                return node;
            }

            bool search(Node* node, int value) {
                if (node == nullptr) return false;

                if (node->data == value) return true;

                if (value < node->data) {
                    return search(node->lChild, value);
                } else {
                    return search(node->rChild, value);
                }
            }

            bool searchnonrecur(Node*node, int value) {
                Node * curr = node;
                while (curr != nullptr) {
                    if (curr->data == value) {
                        return true;
                    }

                    if (value < curr->data) {
                        curr = curr->lChild;
                    } else {
                        curr = curr->rChild;  
                    }
                }
                return false;
            }

            Node* findMin(Node* node){
                if (node == nullptr) return nullptr;
                while (node->lChild != nullptr) {
                    node = node->lChild;
                }
                return node;
            }

            Node* findMax(Node* node);
            void destroy(Node* node);

            void inorder(Node* node);
            void preorder(Node* node) {
                if (node == nullptr) {
                    return;
                }
                cout << node->data << " ";
                preorder(node->lChild);
                preorder(node->rChild);
            };

            void postorder(Node* node);

            int height(Node* node) {
                if (node == nullptr) return 0;

                int height_lst = height(node->lChild);
                int height_rst = height(node->rChild);

                return 1+ max(height_lst,height_lst);
                }

            int countNodes(Node* node);

            int countLeaves(Node* node) {
                if (node == nullptr) return 0;

                int leaves = 0;
                stack<Node*> stk;
                stk.push(node);

                while (!stk.empty()) {
                    Node* top = stk.top();
                    stk.pop();

                    // If the node has no children → leaf node
                    if (top->lChild == nullptr && top->rChild == nullptr) {
                        leaves++;
                    }

                    // Push both children if they exist
                    if (top->rChild) stk.push(top->rChild);
                    if (top->lChild) stk.push(top->lChild);
                }

                return leaves;
            }


            Node* findSuccessor(Node* node, int value) {

            }
            Node* findPredecessor(Node* node, int value);

    public:
        Bst() { root = nullptr; }
        // ~Bst() { destroy(root); }

        // -------------------------
        // Public interface
        // -------------------------
        void insert(int value) {
            root = insert(root, value);
        };

        void insertnonrecur(int value) {
            Node * newNode = new Node(value);

            if (root == nullptr) {
                root = newNode;
                return;
            }

            Node * curr = root;
            Node * parent;

            while (curr != nullptr) {
                parent = curr;
                if (value < curr->data) {
                    curr = curr->lChild;
                } else {
                    curr = curr->rChild;
                }
            }

            if (value < parent->data) {
                parent->lChild = newNode;
            } else {
                parent->rChild = newNode;
            }
        }

        void remove(int value) {
            root = remove(root, value);
        }
        bool search(int value) {
            return search(root, value);
        }

        Node* findMin();
        Node* findMax();
        bool isEmpty();

        void inorder();
        void preorder() {
            preorder(root);
        };
        void postorder();
        void levelOrder();

        int height();
        int countNodes();
        int countLeaves();
        Node* findSuccessor(int value);
        Node* findPredecessor(int value);
};

int main() {
    Bst b;
    b.insert(50);
    b.insert(30);
    b.insert(70);
    b.insert(20);
    b.insert(40);
    b.insert(25);
    b.insertnonrecur(22);

    cout << "\nPreorder before deletion: ";
    b.preorder();

    b.remove(22);
    cout << "\nPreorder after deleting 22: ";
    b.preorder();

    b.remove(30);
    cout << "\nPreorder after deleting 30: ";
    b.preorder();

    b.remove(50);
    cout << "\nPreorder after deleting 50 (root): ";
    b.preorder();

    return 0;
}