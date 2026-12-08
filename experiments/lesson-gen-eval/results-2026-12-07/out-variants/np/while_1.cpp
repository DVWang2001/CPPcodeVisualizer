#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先把 n 設為 6，這就是要開始的數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;   //@ @guide {sequence} @tts [next] 建立一個空向量，用來記錄每一步的數字 @layout sidebar:50 open:container close:locals
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把起始的 n={n} 放進序列裡 @layout sidebar:50 open:container close:locals
    while (n != 1) {        //@ @guide {sequence} @tts [next] 只要 n 還不等於 1，就繼續迴圈 | @2 [next] 這一圈結束了，檢查 n 還是不是 1 @layout sidebar:50 open:container close:locals
        if (n % 2 == 0) {   //@ @guide n={n} @tts [next] 檢查 n={n} 是偶數還是奇數 | @2 [next] 再檢查一次，n={n} @layout sidebar:50 open:container close:locals
            n = n / 2;      //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 n={n} @layout sidebar:50 open:container close:locals
        } else {            //@ @guide n={n} @tts [next] n 是奇數，走到 else 分支 @layout sidebar:50 open:container close:locals
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] n 是奇數，算 3n+1，變成 n={n} @layout sidebar:50 open:container close:locals
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n={n} 加到序列尾端 @layout sidebar:50 open:container close:locals
    }
    return 0;               //@ @guide {sequence} @tts [next] n 等於 1 了，迴圈結束，最終序列是 {sequence} @layout sidebar:60 open:container close:locals
}