#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先宣告 n，初始值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一步的數字 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把起始數字 {n} 放進 sequence，這是第一個項目 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide n={n} @tts [next] 進入迴圈，檢查 n 是否等於 1 | @2 [next] 這一圈結束，回來檢查 n={n} 是否還不等於 1 @layout sidebar:50 open:container
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 判斷 n={n} 是偶數還是奇數 | @2 [next] 繼續判斷 n={n} @layout sidebar:50 open:container
            n = n / 2;     //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} @layout sidebar:50 open:container
        } else {           //@ @tts [next] 進入奇數分支 @layout sidebar:50 open:container
            n = 3 * n + 1; //@ @guide n={n} @tts [next] n 是奇數，算 3n+1，變成 {n} @layout sidebar:50 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新的 {n} 放進 sequence 尾端 @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經變成 1，迴圈結束，整個序列是 {sequence} @layout sidebar:60 open:container
}