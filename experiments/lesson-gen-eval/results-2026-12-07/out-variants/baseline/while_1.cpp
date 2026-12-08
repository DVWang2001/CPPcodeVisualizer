#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide {n} @tts [next] 宣告 n，初始值是 {n}，這是 3n+1 數列的起始數字 @layout sidebar:50 open:container
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立空向量 sequence，用來記錄數列中的每一個數字 @layout sidebar:50 open:container
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n 放進 sequence 尾端，現在 sequence 是 {sequence} @layout sidebar:50 open:container
    while (n != 1) {  //@ @guide {n} @tts [next] 進入 while 迴圈，檢查 n 是否不等於 1，目前 n 是 {n} | @2 [next] 繼續檢查迴圈條件，n 是 {n} @layout sidebar:50 open:container
        if (n % 2 == 0) {  //@ @guide {n} @tts [next] 判斷 n 是否為偶數，n 是 {n} | @2 [next] 繼續判斷，n 是 {n} @layout sidebar:50 open:container
            n = n / 2;  //@ @guide {n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:50 open:container
        } else {
            n = 3 * n + 1;  //@ @guide {n} @tts [next] n 是奇數，乘以 3 再加 1，n 變成 {n} @layout sidebar:50 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n 放進 sequence，現在 sequence 是 {sequence} @layout sidebar:50 open:container
    }
    return 0;  //@ @guide {n} @tts [next] 迴圈結束，n 已經變成 1，程式準備結束 @layout sidebar:50 open:container
}  //@ @guide {sequence} @tts [continue] 主函式結束，整個程式執行完畢 @layout sidebar:60 open:container