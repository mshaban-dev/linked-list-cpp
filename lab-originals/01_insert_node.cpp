#include <iostream>

using namespace std;

struct Listnode {
    double val;
    Listnode* next;
    Listnode(double v) : val(v), next(NULL) {}
};

class LinkedList {
public:
    Listnode* head;

    LinkedList() : head(NULL) {}

    void insertNode(int pos, double val) {
        if (pos < 0) return;
        Listnode* newNode = new Listnode(val);
        if (pos == 0) {
            newNode->next = head;
            head = newNode;
            return;
        }
        Listnode* temp = head;
        for (int i = 0; i < pos - 1 && temp != NULL; i++) {
            temp = temp->next;
        }
        if (temp == NULL) {
            delete newNode;
            return;
        }
        newNode->next = temp->next;
        temp->next = newNode;
    }

    int findNodeByVal(double val) {
        Listnode* temp = head;
        int pos = 0;
        while (temp != NULL) {
            if (temp->val == val) return pos;
            temp = temp->next;
            pos++;
        }
        return -1;
    }

    int findNodeByPos(int pos) {
        if (pos < 0) return -1;
        Listnode* temp = head;
        for (int i = 0; i < pos && temp != NULL; i++) {
            temp = temp->next;
        }
        if (temp == NULL) return -1;
        return temp->val;
    }

    Listnode* GetPreviousNode(Listnode* CurrentNode) {
        if (head == NULL || head == CurrentNode || CurrentNode == NULL) return NULL;
        Listnode* temp = head;
        while (temp != NULL && temp->next != CurrentNode) {
            temp = temp->next;
        }
        return temp;
    }
};
