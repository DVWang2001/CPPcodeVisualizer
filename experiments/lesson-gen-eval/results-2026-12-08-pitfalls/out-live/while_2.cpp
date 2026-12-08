#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 宣告 n，初始值是 {n} @layout sidebar:50 open:container
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，準備紀錄數列 @layout sidebar:50 open:container
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n={n} 放進 sequence，這是數列的第一個數字 @layout sidebar:50 open:container
    while (n != 1) {  //@ @guide n={n} @tts [next] 判斷 n 是否等於 1，目前 n={n} | @2 [next] 回到迴圈條件，n={n}，看看是否還要繼續 @layout sidebar:50 open:container
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 檢查 n 是否為偶數，目前 n={n} | @2 [next] 再次檢查偶數，n={n} @layout sidebar:50 open:container
            n = n / 2;  //@ @guide n={n} @tts [next] n 是偶數，除以 2，n 變成 {n} | @2 [next] n 又變成 {n} @layout sidebar:50 open:container
        } else {  //@ @guide n={n} @tts [next] n 是奇數，走到 else 分支 | @2 [next] n 又是奇數，走到 else 分支 @layout sidebar:50 open:container
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] n 是奇數，計算 3n+1，n 變成 {n} | @2 [next] n 又變成 {n} @layout sidebar:50 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n={n} 加到 sequence 尾端 | @2 [next] sequence 變成 {sequence} @layout sidebar:50 open:container
    }
    return 0;  //@ @guide n={n} {sequence} @tts [continue] n 已經等於 1，迴圈結束，最終數列是 {sequence}，程式結束 @layout sidebar:50 open:container
}