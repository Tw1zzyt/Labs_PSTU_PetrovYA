// ЛР 4. Вариант 17: двунаправленное кольцо на массиве
#include <iostream>
#include <vector>
using namespace std;
void printLeft(const vector<int>& a,int k) {
    int n=(int)a.size();
    if(!n) return;
    cout << "Обход влево: ";
    for(int j=0;j<n;j++) cout << a[(k-1-j+n)%n] << ' ';
    cout << '\n';
}
void printRight(const vector<int>& a,int k) {
    int n=(int)a.size();
    if(!n) return;
    cout << "Обход вправо: ";
    for(int j=0;j<n;j++) cout << a[(k-1+j)%n] << ' ';
    cout << '\n';
}
int main() {
    int n,k;
    cout << "Количество элементов (1..100): "; cin >> n;
    if(n<1||n>100) { cout<<"Некорректный размер\n"; return 1; }
    vector<int> a(n);
    cout << "Введите элементы:\n";
    for(int &x:a) cin>>x;
    cout << "Введите K (1.." << n << "): "; cin>>k;
    if(k<1||k>n) { cout<<"Некорректное K\n"; return 1; }
    printLeft(a,k);
    // Добавление копии первого и последнего элементов кольца.
    a.insert(a.begin(),a.front());
    a.push_back(a[a.size()-2]);
    cout << "После добавления первого и последнего элементов: ";
    for(int x:a) cout<<x<<' ';
    cout<<'\n';
    // K относится к исходному элементу; после вставки в начало индекс +1.
    printRight(a,k+1);
}
