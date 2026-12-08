#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先把 n 設為 6，這就是要開始的數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量，用來記錄每一步的數字 @layout sidebar:50 open:container close:locals
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把起始的 {n} 先放進向量裡 @layout sidebar:50 open:container close:locals
    while (n != 1) {   //@ @guide n={n} @tts [next] 還沒到 1，繼續算下一步 | @2 [next] 回到條件判斷，n={n}，還沒到 1，繼續 | @3 [continue] 終於到 1 了，迴圈結束 @layout sidebar:50 open:container close:locals
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 判斷 n={n} 是偶數還是奇數 | @2 [next] 判斷 n={n}，還是繼續看 @layout sidebar:50 open:container close:locals
            n = n / 2;     //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} @layout sidebar:50 open:container close:locals
        } else {           //@ @guide n={n} @tts [next] n 是奇數，用 3n+1 的規則 @layout sidebar:50 open:container close:locals
            n = 3 * n + 1; //@ @guide n={n} @tts [next] 算出 3×{n}+1，變成 {n} @layout sidebar:50 open:container close:locals
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把剛算出的 {n} 放進向量尾端 @layout sidebar:50 open:container close:locals
    }
    return 0;          //@ @guide 序列長度={sequence.size()} @tts [continue] 迴圈結束，序列算完了，程式結束 @layout sidebar:50 open:container close:locals
}