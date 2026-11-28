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
};

int main() {
    LinkedList list;
    
    list.insertNode(0, 9);
    list.insertNode(0, 4);
    list.insertNode(0, 3);
    
    int result1 = list.findNodeByVal(4);
    cout << result1 << endl;
    
    int result2 = list.findNodeByVal(10);
    cout << result2 << endl;
    
    return 0;
}
