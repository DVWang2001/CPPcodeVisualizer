#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先宣告 n，初始值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一個數字 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把 n={n} 放進 sequence，這是起點 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide {n} @tts [next] 進入迴圈，檢查 n 是否等於 1，目前 n 是 {n} | @2 [next] 這一圈結束，回來檢查 n 是否等於 1，目前 n 是 {n} @layout sidebar:50 open:container
        if (n % 2 == 0) {  //@ @guide {n} @tts [next] 判斷 n={n} 是否為偶數 | @2 [next] 再次判斷，n={n} 是否為偶數 @layout sidebar:45 open:container
            n = n / 2;     //@ @guide {n} @tts [next] n 是偶數，除以 2，n 變成 {n} | @2 [next] n={n}，除以 2 後變成 {n} @layout sidebar:45 open:container
        } else {         //@ @guide {n} @tts [next] n 是奇數，計算 3n+1，n 變成 {n} | @2 [next] n={n}，計算 3n+1 後變成 {n} @layout sidebar:45 open:container
            n = 3 * n + 1; //@ @guide {n} @tts [next] n 是奇數，3×{n}+1，n 變成 {n} | @2 [next] n={n}，3×{n}+1 後變成 {n} @layout sidebar:45 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新的 n={n} 放進 sequence @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，sequence 最終內容是 {sequence} @layout sidebar:60 open:container
}