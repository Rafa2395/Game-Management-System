#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Game {
    int gameId;
    string gameName;
    int gameRating;
};

struct Node {
    Game game;
    Node* left;
    Node* right;
    int height;
};

int getHeight(Node* node) {
    return node ? node->height : 0;
}

int getBalance(Node* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

Node* createNode(int gameId, const string& gameName, int gameRating) {
    Node* node = new Node();
    node->game = {gameId, gameName, gameRating};
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

Node* insert(Node* node, int gameId, const string& gameName, int gameRating) {
    if (!node) return createNode(gameId, gameName, gameRating);

    if (gameId < node->game.gameId) {
        node->left = insert(node->left, gameId, gameName, gameRating);
    } else if (gameId > node->game.gameId) {
        node->right = insert(node->right, gameId, gameName, gameRating);
    } else {
        return node;
    }

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && gameId < node->left->game.gameId) return rightRotate(node);
    if (balance < -1 && gameId > node->right->game.gameId) return leftRotate(node);
    if (balance > 1 && gameId > node->left->game.gameId) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && gameId < node->right->game.gameId) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

Node* minValueNode(Node* node) {
    Node* current = node;
    while (current->left) current = current->left;
    return current;
}

Node* deleteNodeById(Node* root, int gameId) {
    if (!root) return root;

    if (gameId < root->game.gameId) {
        root->left = deleteNodeById(root->left, gameId);
    } else if (gameId > root->game.gameId) {
        root->right = deleteNodeById(root->right, gameId);
    } else {
        if (!root->left || !root->right) {
            Node* temp = root->left ? root->left : root->right;
            if (!temp) {
                temp = root;
                root = NULL;
            } else {
                *root = *temp;
            }
            delete temp;
        } else {
            Node* temp = minValueNode(root->right);
            root->game = temp->game;
            root->right = deleteNodeById(root->right, temp->game.gameId);
        }
    }

    if (!root) return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* deleteNodeByName(Node* root, const string& gameName) {
    if (!root) return root;

    string lowerGameName = gameName;
    transform(lowerGameName.begin(), lowerGameName.end(), lowerGameName.begin(), ::tolower);

    string lowerCurrentName = root->game.gameName;
    transform(lowerCurrentName.begin(), lowerCurrentName.end(), lowerCurrentName.begin(), ::tolower);

    if (lowerGameName < lowerCurrentName) {
        root->left = deleteNodeByName(root->left, gameName);
    } else if (lowerGameName > lowerCurrentName) {
        root->right = deleteNodeByName(root->right, gameName);
    } else {
        if (!root->left || !root->right) {
            Node* temp = root->left ? root->left : root->right;
            if (!temp) {
                temp = root;
                root = NULL;
            } else {
                *root = *temp;
            }
            delete temp;
        } else {
            Node* temp = minValueNode(root->right);
            root->game = temp->game;
            root->right = deleteNodeById(root->right, temp->game.gameId);
        }
    }

    if (!root) return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void inorder(Node* root) {
    if (root) {
        inorder(root->left);
        cout << "GameID: " << root->game.gameId << ", GameName: " << root->game.gameName << ", GameRating: " << root->game.gameRating << endl;
        inorder(root->right);
    }
}

int main() {
    Node* root = NULL;
    int choice, gameId = 1;
    string gameName;
    int gameRating;

    while (true) {
        cout << "\n1. Insert\n2. Display\n3. Delete\n4. Exit\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Game Name: ";
                cin >> gameName;
                cout << "Enter Game Rating: ";
                cin >> gameRating;
                root = insert(root, gameId++, gameName, gameRating);
                break;
            case 2:
                inorder(root);
                break;
            case 3:
                cout << "Delete by:\n1. GameID\n2. GameName\nEnter your choice: ";
                int deleteChoice;
                cin >> deleteChoice;
                if (deleteChoice == 1) {
                    int delGameId;
                    cout << "Enter GameID: ";
                    cin >> delGameId;
                    root = deleteNodeById(root, delGameId);
                } else if (deleteChoice == 2) {
                    cout << "Enter Game Name: ";
                    cin >> gameName;
                    root = deleteNodeByName(root, gameName);
                } else {
                    cout << "Invalid choice!" << endl;
                }
                break;
            case 4:
                exit(0);
            default:
                cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}

