#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先把 n 設為 6，這就是要開始的數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一步的數字 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把起始的 {n} 放進 sequence，這是第一個數字 @layout sidebar:55 open:container
    while (n != 1) {  //@ @guide {sequence} @tts [next] 進入迴圈，只要 n 不等於 1 就繼續 | @2 [next] 這一圈結束，檢查 n 是不是還不等於 1
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 判斷 n 是偶數還是奇數，目前 n={n} | @2 [next] 繼續判斷，n={n}
            n = n / 2;  //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} | @2 [next] 再除一次，n={n}
        } else {  //@ @guide n={n} @tts [next] n 是奇數，走到 else 分支 | @2 [next] 繼續判斷，n={n}
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] n 是奇數，乘以 3 再加 1，變成 {n} | @2 [next] 再算一次，n={n}
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把算出來的 {n} 放進 sequence @layout sidebar:55 open:container
    }
    return 0;  //@ @guide {sequence} @tts [continue] n 變成 1 了，迴圈結束，整個序列是 {sequence} @layout sidebar:60 open:container close:locals
}