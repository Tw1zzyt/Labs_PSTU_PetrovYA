// ЛР 8. Вариант 17: бинарный файл фильмов
// Удалить записи со стоимостью выше порога, добавить фильм в начало файла.
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdio>
using namespace std;

struct Film {
    char title[60];
    char director[60];
    int year;
    double cost;
};

void writeFile(const string &path, const vector<Film> &v) {
    ofstream f(path, ios::binary | ios::trunc);
    if (!f)
        throw runtime_error("Не удалось открыть файл для записи");

    int n = (int)v.size();
    f.write((char *)&n, sizeof n);
    if (n)
        f.write((char *)v.data(), n * sizeof(Film));
}

vector<Film> readFile(const string &path) {
    ifstream f(path, ios::binary);
    if (!f)
        return {};

    int n = 0;
    f.read((char *)&n, sizeof n);
    if (!f || n < 0 || n > 10000)
        throw runtime_error("Поврежденный файл");

    vector<Film> v(n);
    if (n)
        f.read((char *)v.data(), n * sizeof(Film));
    if (!f)
        throw runtime_error("Ошибка чтения файла");

    return v;
}

Film makeFilm(string t, string d, int y, double c) {
    Film x{};
    snprintf(x.title, sizeof x.title, "%s", t.c_str());
    snprintf(x.director, sizeof x.director, "%s", d.c_str());
    x.year = y;
    x.cost = c;
    return x;
}

void print(const vector<Film> &v) {
    if (v.empty()) {
        cout << "Файл пуст\n";
        return;
    }

    for (size_t i = 0; i < v.size(); i++)
        cout << i + 1 << ") " << v[i].title << " | " << v[i].director << " | "
             << v[i].year << " | " << v[i].cost << '\n';
}

int main() try {
    vector<Film> films = {
        makeFilm("Solaris", "Tarkovsky", 1972, 120),
        makeFilm("Stalker", "Tarkovsky", 1979, 180),
        makeFilm("Arrival", "Villeneuve", 2016, 250),
        makeFilm("Interstellar", "Nolan", 2014, 300),
        makeFilm("The Matrix", "Wachowski", 1999, 90)
    };

    const string path = "films.dat";
    writeFile(path, films);

    cout << "Исходный бинарный файл:\n";
    print(readFile(path));

    double limit;
    cout << "Порог стоимости: ";
    cin >> limit;

    films = readFile(path);
    vector<Film> kept;
    for (const Film &f : films)
        if (f.cost <= limit)
            kept.push_back(f);

    string title, director;
    int year;
    double cost;

    cout << "Новый фильм (название режиссер год стоимость): ";
    cin >> ws;
    getline(cin, title);
    getline(cin, director);
    cin >> year >> cost;

    kept.insert(kept.begin(), makeFilm(title, director, year, cost));
    writeFile(path, kept);

    cout << "Результат:\n";
    print(readFile(path));
} catch (const exception &e) {
    cerr << "Ошибка: " << e.what() << '\n';
    return 1;
}