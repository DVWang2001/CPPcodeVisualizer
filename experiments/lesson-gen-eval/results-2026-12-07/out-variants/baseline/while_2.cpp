#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;  //@ @guide {n} @tts [next] 我們從 n = {n} 開始，這是 Collatz 數列的起始值 @layout sidebar:50 open:container
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄數列中的每個數字 @layout sidebar:55 open:container close:locals
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把起始值 {n} 放進 sequence 裡 @layout sidebar:55 open:container
    while (n != 1) {  //@ @guide {n} @tts [next] 當 n 不等於 1 時，繼續執行迴圈 | @2 [next] n 還是 {n}，繼續下一圈 @layout sidebar:50 open:container
        if (n % 2 == 0) {  //@ @guide {n} @tts [next] 判斷 n 是否為偶數 | @2 [next] 判斷 n={n} 是否為偶數 @layout sidebar:40 open:container
            n = n / 2;  //@ @guide {n} @tts [next] n 是偶數，除以 2，n 變成 {n} | @2 [next] n 除以 2 後變成 {n} @layout sidebar:40 open:container
        } else {
            n = 3 * n + 1;  //@ @guide {n} @tts [next] n 是奇數，乘以 3 再加 1，n 變成 {n} | @2 [next] n 變成 {n} @layout sidebar:40 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n={n} 加入 sequence | @2 [next] 繼續把 {n} 加入 sequence @layout sidebar:55 open:container
    }
    return 0;  //@ @tts [next] 數列已經跑到 1，準備結束程式 @layout sidebar:60 open:watch_table
}  //@ @tts [continue] 程式執行完畢 @layout sidebar:60 open:watch_table