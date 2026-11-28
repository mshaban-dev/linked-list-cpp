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

    int findNodeByPos(int pos) {
        if (pos < 0) return -1;
        Listnode* temp = head;
        for (int i = 0; i < pos && temp != NULL; i++) {
            temp = temp->next;
        }
        if (temp == NULL) return -1;
        return temp->val;
    }
};

int main() {
    LinkedList list;
    
    list.insertNode(0, 9);
    list.insertNode(0, 4);
    list.insertNode(0, 3);
    
    cout << list.findNodeByPos(0) << endl;
    cout << list.findNodeByPos(2) << endl;
    cout << list.findNodeByPos(5) << endl;
    
    return 0;
}
