#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 宣告 n，初值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄數列 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把 n={n} 放進 sequence，這是數列的第一個數字 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide n={n} @tts [next] 判斷 n 是否等於 1，目前 n 是 {n} | @2 [next] 回到迴圈條件，n={n}，看是否要繼續 @layout sidebar:50 open:container
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 檢查 n={n} 是否為偶數 | @2 [next] 再次檢查，n={n}，判斷結果可能不同 @layout sidebar:50 open:container
            n = n / 2;     //@ @guide n={n} @tts [next] n 是偶數，除以 2，n 變成 {n} | @2 [next] n={n}，再次除以 2 @layout sidebar:50 open:container
        } else {         //@ @guide n={n} @tts [next] n 是奇數，執行 3n+1 | @2 [next] n={n}，再次進入奇數分支 @layout sidebar:50 open:container
            n = 3 * n + 1; //@ @guide n={n} @tts [next] n 是奇數，3n+1 後 n 變成 {n} | @2 [next] n={n}，再次計算 3n+1 @layout sidebar:50 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新的 n={n} 加到 sequence 尾端 | @2 [next] 第 {sequence.size()} 個數字，n={n} @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，最終數列是 {sequence} @layout sidebar:60 open:container close:locals
}