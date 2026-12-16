// ЛР 10. Вариант 17: динамический массив строк, удалить самую длинную строку
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Количество строк: ";
    cin >> n;

    if (n <= 0 || n > 1000) {
        cout << "Некорректное количество\n";
        return 1;
    }

    string *a = new string[n];

    cout << "Введите строки:\n";
    cin.ignore();

    for (int i = 0; i < n; i++)
        getline(cin, a[i]);

    int idx = 0;
    for (int i = 1; i < n; i++)
        if (a[i].size() > a[idx].size())
            idx = i;

    cout << "Удаляемая самая длинная строка №" << idx + 1 << ": " << a[idx] << '\n';

    string *b = new string[n - 1];
    for (int i = 0, j = 0; i < n; i++)
        if (i != idx)
            b[j++] = a[i];

    delete[] a;

    cout << "Результирующий динамический массив:\n";
    for (int i = 0; i < n - 1; i++)
        cout << i + 1 << ") " << b[i] << '\n';

    delete[] b;
}