#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先宣告 n，初值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一步的數字 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把 n={n} 放進 sequence，這是起點 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide {n} @tts [next] 進入迴圈，檢查 n={n} 是否等於 1 | @2 [next] 回到迴圈條件，n={n}，看看要不要繼續 @layout sidebar:55 open:container
        if (n % 2 == 0) {  //@ @guide {n} @tts [next] 判斷 n={n} 是否為偶數 | @2 [next] 再次判斷，n={n}，看看走哪一條路 @layout sidebar:55 open:container
            n = n / 2;     //@ @guide {n} @tts [next] n 是偶數，除以 2，變成 {n} @layout sidebar:55 open:container
        } else {
            n = 3 * n + 1; //@ @guide {n} @tts [next] n 是奇數，乘 3 再加 1，變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新的 n={n} 放進 sequence @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [next] 迴圈結束，n 已經變成 1，整個序列是 {sequence} @layout sidebar:60 open:container close:locals
}