// ЛР 5. Вариант 17: максимальная сумма подмассива 3x3 в матрице N x M
#include <iostream>
#include <vector>
#include <limits>
using namespace std;
struct Result { long long sum; int row,col; };
Result max3x3(const vector<vector<int>>& a) {
    int n=a.size(),m=a[0].size();
    Result best{numeric_limits<long long>::min(),0,0};
    for(int i=0;i+2<n;i++) for(int j=0;j+2<m;j++) {
        long long s=0;
        for(int r=i;r<i+3;r++) for(int c=j;c<j+3;c++) s+=a[r][c];
        if(s>best.sum) best={s,i,j};
    }
    return best;
}
int main() {
    int n,m; cout<<"Введите N и M (не меньше 3): "; cin>>n>>m;
    if(n<3||m<3||n>100||m>100) { cout<<"Размеры должны быть от 3 до 100\n"; return 1; }
    vector<vector<int>> a(n,vector<int>(m));
    cout<<"Введите матрицу:\n";
    for(auto &row:a) for(int &x:row) cin>>x;
    Result z=max3x3(a);
    cout<<"Максимальная сумма подмассива 3x3 = "<<z.sum
        <<", левый верхний угол (строка, столбец) = ("
        <<z.row+1<<", "<<z.col+1<<")\nПодмассив:\n";
    for(int i=z.row;i<z.row+3;i++) {
        for(int j=z.col;j<z.col+3;j++) cout<<a[i][j]<<'\t';
        cout<<'\n';
    }
}
