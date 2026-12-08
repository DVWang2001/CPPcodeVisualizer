#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先把 n 設為 6，這就是要開始的數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一步的數字 @layout sidebar:55 open:container close:locals
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把起始的 {n} 先放進向量裡 @layout sidebar:55 open:container close:locals
    while (n != 1) {   //@ @guide n={n} @tts [next] 判斷 n 是否等於 1，目前 n 是 {n} | @2 [next] 回到條件判斷，n={n}，看看要不要繼續 @layout sidebar:45 open:container close:locals
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 檢查 n 是否為偶數，目前 n={n} | @2 [next] 再次檢查，n={n} @layout sidebar:45 open:container close:locals
            n = n / 2;     //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} @layout sidebar:45 open:container close:locals
        } else {           //@ @guide n={n} @tts [next] n 是奇數，走到 else 分支 @layout sidebar:45 open:container close:locals
            n = 3 * n + 1; //@ @guide n={n} @tts [next] n 是奇數，乘以 3 再加 1，變成 {n} @layout sidebar:45 open:container close:locals
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把剛才算出的 {n} 放進向量尾端 @layout sidebar:55 open:container close:locals
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經變成 1，迴圈結束，程式執行完畢 @layout sidebar:60 open:container close:locals
}