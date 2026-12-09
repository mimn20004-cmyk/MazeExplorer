// BST.h : binary search tree for the visited cells (member 4)

#include <iostream>
using namespace std;
#include <cstddef>

const int MAX_MAZE     = 50;                      // max rows / cols of the maze
const int DEFAULT_COLS = 8;
const int MAX_NODES    = MAX_MAZE * MAX_MAZE;     // max cells in the tree = 2500

static int treeCount = 0;

static bool treeQuiet = false;

// turn the tree messages off while DFS / BFS run
void setTreeQuiet(bool isQuiet) {
    treeQuiet = isQuiet;
}

// cell structure : one record of a maze cell
struct cell {
    int row;
    int column;
    int cellKey;
};

// cellKey = row * columns + column  (zero based)
int calculateKey(int row, int column, int numberOfColumns) {
    return row * numberOfColumns + column;
}

// Node structure of the binary search tree
struct Node {
    cell      data;
    Node* leftChild;
    Node* rightChild;

    Node(const cell& cellValue) {
        data = cellValue; leftChild = NULL; rightChild = NULL;
    }
};

// check the cell values before inserting
bool validateCell(const cell& cellValue, int numberOfColumns) {
    if (cellValue.row < 0 || cellValue.row >= MAX_MAZE) {
        cout << "[BST] Invalid row " << cellValue.row
             << ". Row must be in [0, " << MAX_MAZE - 1 << "]." << endl;
        return false;
    }
    if (cellValue.column < 0 || cellValue.column >= numberOfColumns) {
        cout << "[BST] Invalid column " << cellValue.column
             << ". Column must be in [0, " << numberOfColumns - 1 << "]." << endl;
        return false;
    }

    int expectedKey = calculateKey(cellValue.row, cellValue.column, numberOfColumns);
    if (cellValue.cellKey != expectedKey) {
        cout << "[BST] CellKey " << cellValue.cellKey << " does not match Row "
             << cellValue.row << " and Column " << cellValue.column
             << " (expected " << expectedKey << ")." << endl;
        return false;
    }
    return true;
}

// number of nodes in the tree (kept in O(1))
int treeSize() {
    return treeCount;
}

// check if the tree is empty
bool isTreeEmpty(Node* root) {
    return root == NULL;
}

// check if the tree reached its capacity
bool isTreeFull() {
    return treeCount >= MAX_NODES;
}

// insert a cell by its row and column
Node* insertTree(Node* root, const cell& cellValue, int numberOfColumns) {
    if (!validateCell(cellValue, numberOfColumns)) {
        cout << "[BST] Insert rejected: the cell data is not valid." << endl;
        return root;
    }
    if (isTreeFull()) {
        cout << "[BST] Insert failed: the tree is full (" << MAX_NODES
             << " cells)." << endl;
        return root;
    }

    Node* newNode = new Node(cellValue);

    if (root == NULL) {
        ++treeCount;
        if (!treeQuiet) {
            cout << "[BST] Inserted cell (row " << cellValue.row << ", column "
                 << cellValue.column << ", key " << cellValue.cellKey
                 << "). Size = " << treeCount << "." << endl;
        }
        return newNode;
    }

    Node* current = root;
    while (true) {
        if (cellValue.cellKey < current->data.cellKey) {
            if (current->leftChild == NULL) {
                current->leftChild = newNode;
                break;
            }
            current = current->leftChild;
        }
        else if (cellValue.cellKey > current->data.cellKey) {
            if (current->rightChild == NULL) {
                current->rightChild = newNode;
                break;
            }
            current = current->rightChild;
        }
        else {
            delete newNode;
            cout << "[BST] Duplicate CellKey " << cellValue.cellKey
                 << " rejected. A cell key must be unique." << endl;
            return root;
        }
    }

    ++treeCount;
    if (!treeQuiet) {
        cout << "[BST] Inserted cell (row " << cellValue.row << ", column "
             << cellValue.column << ", key " << cellValue.cellKey
             << "). Size = " << treeCount << "." << endl;
    }
    return root;
}

// insert a cell record in the tree
Node* insertTree(Node* root, int row, int column, int numberOfColumns) {
    cell cellValue;
    cellValue.row     = row;
    cellValue.column  = column;
    cellValue.cellKey = calculateKey(row, column, numberOfColumns);
    return insertTree(root, cellValue, numberOfColumns);
}

// delete a cell by its key  (3 cases)
Node* deleteTree(Node* root, int cellKey) {
    if (root == NULL) {
        cout << "[BST] Delete failed: the tree is empty." << endl;
        return root;
    }

    Node* parent  = NULL;
    Node* current = root;
    while (current != NULL && current->data.cellKey != cellKey) {
        parent = current;
        if (cellKey < current->data.cellKey) {
            current = current->leftChild;
        }
        else {
            current = current->rightChild;
        }
    }

    if (current == NULL) {
        cout << "[BST] Delete failed: CellKey " << cellKey
             << " does not exist in the tree." << endl;
        return root;
    }

    // case 1 : no child or one child -> link the child to the parent
    if (current->leftChild == NULL || current->rightChild == NULL) {
        Node* child = NULL;
        if (current->leftChild != NULL) {
            child = current->leftChild;
        }
        else {
            child = current->rightChild;
        }

        if (parent == NULL) {
            root = child;
        }
        else if (parent->leftChild == current) {
            parent->leftChild = child;
        }
        else {
            parent->rightChild = child;
        }
        delete current;
    }
    else {
        // case 2 : two children -> take the smallest node of the right subtree
        Node* successorParent = current;
        Node* successor = current->rightChild;
        while (successor->leftChild != NULL) {
            successorParent = successor;
            successor = successor->leftChild;
        }

        current->data = successor->data;

        if (successorParent->leftChild == successor) {
            successorParent->leftChild = successor->rightChild;
        }
        else {
            successorParent->rightChild = successor->rightChild;
        }
        delete successor;
    }

    --treeCount;
    if (!treeQuiet) {
        cout << "[BST] Deleted CellKey " << cellKey
             << ". Size = " << treeCount << "." << endl;
    }
    return root;
}

// search a key in the tree
Node* searchTree(Node* root, int cellKey) {
    Node* current = root;
    while (current != NULL && current->data.cellKey != cellKey) {
        if (cellKey < current->data.cellKey) {
            current = current->leftChild;
        }
        else {
            current = current->rightChild;
        }
    }
    return current;
}

// search a key and return the whole cell record
bool findCell(Node* root, int cellKey, cell& foundCell) {
    Node* foundNode = searchTree(root, cellKey);
    if (foundNode == NULL) {
        return false;
    }
    foundCell = foundNode->data;
    return true;
}

// inorder : left , root , right  (sorted by key)
void inorder(Node* root) {
    if (root == NULL) {
        cout << "[BST] Inorder traversal: the tree is empty." << endl;
        return;
    }
    if (root->leftChild != NULL) {
        inorder(root->leftChild);
    }
    cout << "(" << root->data.row << "," << root->data.column
         << ") key=" << root->data.cellKey << "   ";
    if (root->rightChild != NULL) {
        inorder(root->rightChild);
    }
}

// preorder : root , left , right
void preorder(Node* root) {
    if (root == NULL) {
        cout << "[BST] Preorder traversal: the tree is empty." << endl;
        return;
    }
    cout << "(" << root->data.row << "," << root->data.column
         << ") key=" << root->data.cellKey << "   ";
    if (root->leftChild != NULL) {
        preorder(root->leftChild);
    }
    if (root->rightChild != NULL) {
        preorder(root->rightChild);
    }
}

// postorder : left , right , root
void postorder(Node* root) {
    if (root == NULL) {
        cout << "[BST] Postorder traversal: the tree is empty." << endl;
        return;
    }
    if (root->leftChild != NULL) {
        postorder(root->leftChild);
    }
    if (root->rightChild != NULL) {
        postorder(root->rightChild);
    }
    cout << "(" << root->data.row << "," << root->data.column
         << ") key=" << root->data.cellKey << "   ";
}

// delete the whole tree
Node* clearTree(Node* root) {
    if (root == NULL) {
        treeCount = 0;
        return NULL;
    }
    if (root->leftChild != NULL) {
        clearTree(root->leftChild);
    }
    if (root->rightChild != NULL) {
        clearTree(root->rightChild);
    }
    delete root;
    treeCount = 0;
    return NULL;
}
