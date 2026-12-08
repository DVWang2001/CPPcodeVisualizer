#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先把 n 設為 6，這就是要開始的數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量，用來記錄每一步的數字 @layout sidebar:50 open:container close:locals
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把起始的 {n} 放進序列，這是第一個數字 @layout sidebar:50 open:container close:locals
    while (n != 1) {  //@ @guide {sequence} @tts [next] 只要 n 還不等於 1，就繼續下一步 | @2 [next] 回到迴圈條件，n 還是 {n}，繼續看下一步 @layout sidebar:50 open:container close:locals
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 檢查 n 是偶數還是奇數，n={n} | @2 [next] 再次檢查，n={n} @layout sidebar:50 open:container close:locals
            n = n / 2;  //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} @layout sidebar:50 open:container close:locals
        } else {  //@ @guide n={n} @tts [next] n 是奇數，用 3n+1 的規則 @layout sidebar:50 open:container close:locals
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] 算出 3×n+1，n 變成 {n} @layout sidebar:50 open:container close:locals
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把剛才算出的 {n} 放進序列 @layout sidebar:50 open:container close:locals
    }
    return 0;  //@ @guide {sequence} @tts [continue] n 已經變成 1，迴圈結束，序列完成：{sequence} @layout sidebar:60 open:container close:locals
}