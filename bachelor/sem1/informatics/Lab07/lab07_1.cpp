// ЛР 7.1. Вариант 17: перегрузка - среднее массива int; количество букв в строке
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;
double task(const int a[], int n) {
    if(n<=0) return 0;
    long long s=0; for(int i=0;i<n;i++) s+=a[i];
    return (double)s/n;
}
int task(const string& s) {
    int n=0;
    for(unsigned char c:s)
        if ((c<128 && isalpha(c)) || (c>=192 && (c&0xC0)!=0x80)) ++n;
    return n;
}
int main() {
    int a[]={2,4,6,8,10};
    string s="Programmirovanie na C++";
    cout<<"Среднее арифметическое массива = "<<task(a,5)<<'\n';
    cout<<"Количество букв в строке = "<<task(s)<<'\n';
}
