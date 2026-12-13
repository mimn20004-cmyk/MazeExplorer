#include <iostream>
using namespace std;

struct node {
    cell  data;
    node* next;
};

static node* head = NULL;
static int  listCount = 0;

bool searchList(int cellKey, cell& foundCell);

bool insertAtEnd(const cell& cellValue) {
    cell existingCell;
    if (searchList(cellValue.cellKey, existingCell)) {
        return false;
    }

    node* newNode = new node;
    newNode->data = cellValue;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    }
    else {
        node* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }

    ++listCount;
    return true;
}

bool deleteByKey(int cellKey) {
    if (head == NULL) {
        cout << "[LIST] Delete failed: the list is empty." << endl;
        return false;
    }

    if (head->data.cellKey == cellKey) {
        node* temp = head;
        head = head->next;
        delete temp;
        --listCount;
        return true;
    }

    node* previous = head;
    node* current  = head->next;
    while (current != NULL && current->data.cellKey != cellKey) {
        previous = current;
        current  = current->next;
    }

    if (current == NULL) {
        cout << "[LIST] Delete failed: CellKey " << cellKey
             << " is not in the list." << endl;
        return false;
    }

    previous->next = current->next;
    delete current;
    --listCount;
    return true;
}

bool updateByKey(int oldCellKey, const cell& newCell) {
    node* current = head;
    while (current != NULL && current->data.cellKey != oldCellKey) {
        current = current->next;
    }
    if (current == NULL) {
        return false;
    }

    cell existingCell;
    if (newCell.cellKey != oldCellKey && searchList(newCell.cellKey, existingCell)) {
        return false;
    }

    current->data = newCell;
    return true;
}

bool searchList(int cellKey, cell& foundCell) {
    node* current = head;
    while (current != NULL) {
        if (current->data.cellKey == cellKey) {
            foundCell = current->data;
            return true;
        }
        current = current->next;
    }
    return false;
}

void displayList() {
    if (head == NULL) {
        cout << "[LIST] The visited-cell record is empty." << endl;
        return;
    }
    cout << "[LIST] Visited cells in order (total " << listCount << "):" << endl;
    node* current = head;
    int counter = 0;
    while (current != NULL) {
        ++counter;
        cout << "  " << counter << ") Cell (row " << current->data.row
             << ", column " << current->data.column
             << ", key " << current->data.cellKey << ")" << endl;
        current = current->next;
    }
}

int listSize() {
    return listCount;
}

bool isListEmpty() {
    return head == NULL;
}

node* clearList() {
    node* current = head;
    while (current != NULL) {
        node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = NULL;
    listCount = 0;
    return NULL;
}
