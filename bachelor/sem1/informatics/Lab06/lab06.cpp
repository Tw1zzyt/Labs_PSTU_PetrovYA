// ЛР 6. Вариант 17: вывести слова, встречающиеся в строке ровно один раз
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <cctype>
using namespace std;

string normalize(string s) {
    // ASCII lowercase plus common two-byte UTF-8 Cyrillic uppercase mapping.
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 'A' && c <= 'Z')
            s[i] = (char)(c - 'A' + 'a');
        else if (i + 1 < s.size() && c == 0xD0) {
            unsigned char d = (unsigned char)s[i + 1];
            if ((d >= 0x90 && d <= 0x9F) || (d >= 0xA0 && d <= 0xAF)) {
                s[i] = (char)0xD0;
                s[i + 1] = (char)(d + 0x20);
            } else if (d == 0x81) {
                s[i] = (char)0xD1;
                s[i + 1] = (char)0x91;
            }
        }
    }
    return s;
}

int main() {
    string line;
    cout << "Введите текст (не более 255 символов, завершите точкой):\n";
    getline(cin, line);

    if (line.size() > 255)
        line.resize(255);

    if (!line.empty() && line.back() == '.')
        line.pop_back();

    stringstream ss(line);
    string w;
    vector<string> words;
    map<string, int> count;

    while (ss >> w) {
        words.push_back(w);
        count[normalize(w)]++;
    }

    cout << "Слова, встречающиеся ровно один раз:\n";

    bool found = false;
    for (const auto &x : words)
        if (count[normalize(x)] == 1) {
            cout << x << '\n';
            found = true;
        }

    if (!found)
        cout << "Таких слов нет\n";
}