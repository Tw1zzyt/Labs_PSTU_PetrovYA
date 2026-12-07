// ЛР 7.2. Вариант 17: prost с переменным числом интервалов
// Первый параметр - количество интервалов, далее передаются пары A,B.
#include <iostream>
#include <cstdarg>
#include <vector>
using namespace std;
bool prime(int x) {
    if(x<2) return false;
    for(int d=2;d*d<=x;d++) if(x%d==0) return false;
    return true;
}
void prost(int intervals, ...) {
    va_list ap; va_start(ap,intervals);
    for(int i=0;i<intervals;i++) {
        int A=va_arg(ap,int), B=va_arg(ap,int);
        if(A>B) swap(A,B);
        cout<<"Простые числа на ["<<A<<", "<<B<<"]: ";
        bool any=false;
        for(int x=A;x<=B;x++) if(prime(x)) { cout<<x<<' '; any=true; }
        if(!any) cout<<"нет";
        cout<<'\n';
    }
    va_end(ap);
}
int main() {
    // По условию вызываем функцию для 3, 5 и 6 интервалов.
    prost(3,  2, 20,  30, 45,  50, 70);
    prost(5,  1, 10,  15, 25,  30, 40,  45, 55,  60, 75);
    prost(6,  2, 12,  14, 28,  30, 44,  46, 60,  62, 78,  80, 100);
}
