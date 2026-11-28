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
        if (pos == 0) {
            Listnode* newNode = new Listnode(val);
            newNode->next = head;
            head = newNode;
            return;
        }
        Listnode* temp = head;
        for (int i = 0; i < pos - 1 && temp != NULL; i++) {
            temp = temp->next;
        }
        if (temp == NULL) return;
        
        Listnode* newNode = new Listnode(val);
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

    void printList() {
        Listnode* temp = head;
        while (temp != NULL) {
            cout << temp->val;
            if (temp->next != NULL) cout << " -> ";
            temp = temp->next;
        }
        cout << " -> NULL" << endl;
    }
};

int main() {
    LinkedList list;
    
    list.insertNode(0, 9);
    list.insertNode(0, 4);
    list.insertNode(0, 3);
    
    cout << "Initial List: ";
    list.printList();

    list.insertNode(0, 6);
    cout << "After insertNode(0, 6): ";
    list.printList();

    list.insertNode(3, 8);
    cout << "After insertNode(3, 8): ";
    list.printList();

    list.insertNode(7, 11);
    cout << "After insertNode(7, 11): ";
    list.printList();

    list.insertNode(1, 2);
    cout << "After insertNode(1, 2): ";
    list.printList();

    return 0;
}
