// ЛР 3. Вариант 17: y=(e^x+e^-x)/2, ряд 1+x^2/2!+...+x^(2n)/(2n)!
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
int main() {
    const int k=10, N=10;
    const double eps=1e-4, a=0.1, b=1.0, h=(b-a)/k;
    cout << fixed << setprecision(8);
    cout << "x\t\tSN(n=10)\tSE(eps)\t\tY=cosh(x)\n";
    for(int i=0;i<=k;i++) {
        double x=a+i*h, term=1.0, sn=1.0;
        for(int n=1;n<=N;n++) {
            term *= x*x/((2*n-1.0)*(2*n));
            sn += term;
        }
        double se=1.0; term=1.0; int n=0;
        do {
            ++n;
            term *= x*x/((2*n-1.0)*(2*n));
            se += term;
        } while(term>=eps && n<1000);
        double y=(exp(x)+exp(-x))/2.0;
        cout << x << '\t' << sn << '\t' << se << '\t' << y << '\n';
    }
}
