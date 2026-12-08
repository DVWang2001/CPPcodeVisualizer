#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 宣告 n，初值是 {n} @layout sidebar:50 open:container
    vector<int> sequence;   //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄數列 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n={n} 放進 sequence 尾端 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide {sequence} @tts [next] 判斷 n 是否等於 1，目前 n={n} | @2 [next] 迴圈繼續，n={n} @layout sidebar:55 open:container
        if (n % 2 == 0) {   //@ @guide {sequence} @tts [next] 判斷 n 是否為偶數，n={n} | @2 [next] 繼續判斷，n={n} @layout sidebar:55 open:container
            n = n / 2;      //@ @guide n={n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:55 open:container
        } else {   //@ @guide {sequence} @tts [next] n 是奇數，進入 else 分支 @layout sidebar:55 open:container
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] n 是奇數，計算 3n+1，n 變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n={n} 放進 sequence 尾端 @layout sidebar:55 open:container
    }
    return 0;   //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，最終序列是 {sequence} @layout sidebar:60 open:container close:locals
}