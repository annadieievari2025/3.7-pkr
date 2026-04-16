#include <iostream>
#include <fstream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

void appendNode(Node*& head, int value) {
    Node* newNode = createNode(value);

    if (head == nullptr) {
        head = newNode;
        return;
    }

    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

Node* buildListFromKeyboard() {
    Node* head = nullptr;
    int n, value;

    cout << "Введіть кількість елементів: ";
    cin >> n;

    cout << "Введіть елементи:\n";
    for (int i = 0; i < n; i++) {
        cin >> value;
        appendNode(head, value);
    }

    return head;
}

Node* buildListFromFile(const string& filename) {
    Node* head = nullptr;
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Не вдалося відкрити файл!" << endl;
        return nullptr;
    }

    int value;
    while (file >> value) {
        appendNode(head, value);
    }

    file.close();
    return head;
}

Node* copyList(Node* head) {
    Node* newHead = nullptr;
    Node* temp = head;

    while (temp != nullptr) {
        appendNode(newHead, temp->data);
        temp = temp->next;
    }

    return newHead;
}

void replaceAll(Node* head, int m, int n) {
    Node* temp = head;

    while (temp != nullptr) {
        if (temp->data == m) {
            temp->data = n;
        }
        temp = temp->next;
    }
}

void freeList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Node* list = nullptr;
    Node* modifiedList = nullptr;

    int choice;

    cout << "Оберіть спосіб введення (1 - клавіатура, 2 - файл): ";
    cin >> choice;

    if (choice == 1) {
        list = buildListFromKeyboard();
    }
    else {
        string filename;
        cout << "Введіть ім'я файлу: ";
        cin >> filename;
        list = buildListFromFile(filename);
    }

    cout << "\nПочатковий список:\n";
    printList(list);

    int m, n;
    cout << "\nВведіть m (що замінюємо): ";
    cin >> m;
    cout << "Введіть n (чим замінюємо): ";
    cin >> n;

    modifiedList = copyList(list);

    replaceAll(modifiedList, m, n);

    cout << "\nРезультат після заміни:\n";
    printList(modifiedList);

    freeList(list);
    freeList(modifiedList);

    return 0;
}