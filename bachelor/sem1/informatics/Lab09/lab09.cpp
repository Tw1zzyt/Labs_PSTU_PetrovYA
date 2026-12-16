// ЛР 9. Вариант 17: текстовый файл F1 -> F2
// Копировать строки, начинающиеся с A, между N1 и N2 включительно,
// затем строки с N2+3 до конца; посчитать слова в последней строке F2.
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cctype>
using namespace std;

int wordCount(const string &s) {
    stringstream ss(s);
    string w;
    int n = 0;
    while (ss >> w)
        n++;
    return n;
}

int main() {
    const string f1 = "F1.txt", f2 = "F2.txt";

    // Создаём исходный файл из 12 строк, чтобы пример был самодостаточным.
    vector<string> sample = {
        "A red fox lives in the forest",
        "The sky is blue",
        "A small bird sings",
        "Programming is a useful skill",
        "Another line starts with A",
        "C++ supports functions",
        "A quiet evening",
        "Text files store lines",
        "A new example row",
        "The last but one line",
        "A final sample sentence",
        "End of file contains words"
    };

    {
        ofstream out(f1);
        for (auto &s : sample)
            out << s << '\n';
    }

    int N1, N2;
    cout << "Введите N1 и N2 (нумерация с 1): ";
    cin >> N1 >> N2;

    if (N1 < 1 || N2 < N1) {
        cout << "Некорректный диапазон\n";
        return 1;
    }

    ifstream in(f1);
    vector<string> lines;
    string s;

    while (getline(in, s))
        lines.push_back(s);

    vector<string> result;

    for (int i = N1; i <= N2 && i <= (int)lines.size(); i++)
        if (!lines[i - 1].empty() && (lines[i - 1][0] == 'A' || lines[i - 1][0] == 'a'))
            result.push_back(lines[i - 1]);

    for (int i = N2 + 3; i <= (int)lines.size(); i++)
        result.push_back(lines[i - 1]);

    {
        ofstream out(f2);
        for (auto &x : result)
            out << x << '\n';
    }

    cout << "Содержимое F2:\n";
    for (auto &x : result)
        cout << x << '\n';

    if (result.empty())
        cout << "F2 пуст: последней строки нет\n";
    else
        cout << "Количество слов в последней строке F2 = " << wordCount(result.back()) << '\n';

    cout << "Созданы файлы F1.txt и F2.txt\n";
}