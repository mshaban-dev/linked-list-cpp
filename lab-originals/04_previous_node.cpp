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

    Listnode* GetPreviousNode(Listnode* CurrentNode) {
        if (head == NULL || head == CurrentNode || CurrentNode == NULL) return NULL;
        Listnode* temp = head;
        while (temp != NULL && temp->next != CurrentNode) {
            temp = temp->next;
        }
        return temp;
    }
};

int main() {
    LinkedList list;
    
    list.insertNode(0, 9);
    list.insertNode(0, 4);
    list.insertNode(0, 3);
    
    Listnode* targetNode1 = list.head->next->next; 
    Listnode* prev1 = list.GetPreviousNode(targetNode1);
    
    if (prev1 != NULL) {
        cout << prev1->val << endl;
    } else {
        cout << "NULL" << endl;
    }
    
    Listnode* targetNode2 = list.head; 
    Listnode* prev2 = list.GetPreviousNode(targetNode2);
    
    if (prev2 != NULL) {
        cout << prev2->val << endl;
    } else {
        cout << "NULL" << endl;
    }
    
    return 0;
}
