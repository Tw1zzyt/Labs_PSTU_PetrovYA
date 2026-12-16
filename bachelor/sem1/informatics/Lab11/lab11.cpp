// ЛР 11. Вариант 17: двусвязный список строк; удалить по номеру,
// добавить K элементов в начало; запись/уничтожение/восстановление из файла.
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Node {
    string value;
    Node *prev = nullptr, *next = nullptr;
};

class DList {
    Node *head = nullptr, *tail = nullptr;

public:
    ~DList() {
        clear();
    }

    void clear() {
        while (head) {
            Node *p = head;
            head = head->next;
            delete p;
        }
        tail = nullptr;
    }

    void pushFront(const string &s) {
        Node *p = new Node{s};
        p->next = head;
        if (head)
            head->prev = p;
        else
            tail = p;
        head = p;
    }

    void pushBack(const string &s) {
        Node *p = new Node{s};
        p->prev = tail;
        if (tail)
            tail->next = p;
        else
            head = p;
        tail = p;
    }

    bool eraseAt(int pos) {
        if (pos < 1)
            return false;

        Node *p = head;
        for (int i = 1; p && i < pos; i++)
            p = p->next;

        if (!p)
            return false;

        if (p->prev)
            p->prev->next = p->next;
        else
            head = p->next;

        if (p->next)
            p->next->prev = p->prev;
        else
            tail = p->prev;

        delete p;
        return true;
    }

    void print() const {
        if (!head) {
            cout << "Список пустой\n";
            return;
        }

        for (Node *p = head; p; p = p->next)
            cout << p->value << " | ";
        cout << '\n';
    }

    void save(const string &name) const {
        ofstream f(name, ios::binary);
        int n = 0;
        for (Node *p = head; p; p = p->next)
            n++;

        f.write((char *)&n, sizeof n);

        for (Node *p = head; p; p = p->next) {
            size_t z = p->value.size();
            f.write((char *)&z, sizeof z);
            f.write(p->value.data(), z);
        }
    }

    void load(const string &name) {
        clear();
        ifstream f(name, ios::binary);
        if (!f)
            return;

        int n = 0;
        f.read((char *)&n, sizeof n);

        for (int i = 0; i < n && f; i++) {
            size_t z = 0;
            f.read((char *)&z, sizeof z);
            if (!f || z > 100000)
                break;

            string s(z, ' ');
            f.read(&s[0], z);
            if (f)
                pushBack(s);
        }
    }
};

int main() {
    DList list;

    int n;
    cout << "Количество исходных строк: ";
    cin >> n;
    cin.ignore();

    if (n < 0 || n > 1000) {
        cout << "Некорректное количество\n";
        return 1;
    }

    for (int i = 0; i < n; i++) {
        string s;
        getline(cin, s);
        list.pushBack(s);
    }

    cout << "Исходный список:\n";
    list.print();

    int pos;
    cout << "Номер элемента для удаления: ";
    cin >> pos;

    if (!list.eraseAt(pos))
        cout << "Элемент с таким номером не найден\n";

    cout << "После удаления:\n";
    list.print();

    int k;
    cout << "Сколько строк добавить в начало: ";
    cin >> k;
    cin.ignore();

    for (int i = 0; i < k; i++) {
        string s;
        cout << "Строка " << i + 1 << ": ";
        getline(cin, s);
        list.pushFront(s);
    }

    cout << "После добавления:\n";
    list.print();

    list.save("list.bin");
    list.clear();

    cout << "После уничтожения: ";
    list.print();

    list.load("list.bin");
    cout << "Восстановленный список:\n";
    list.print();
}