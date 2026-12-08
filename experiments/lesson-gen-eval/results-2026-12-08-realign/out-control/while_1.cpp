#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先宣告 n，初始值是 {n} @layout sidebar:50 open:container
    vector<int> sequence;   //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一步的數字 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把起始數字 {n} 放進序列裡 @layout sidebar:55 open:container
    while (n != 1) {        //@ @guide n={n} @tts [next] 進入迴圈，檢查 n 是否等於 1，目前 n 是 {n} | @2 [continue] 迴圈條件判斷，n={n}，已熟悉，跳過 @layout sidebar:50 open:container
        if (n % 2 == 0) {   //@ @guide n={n} @tts [next] 判斷 n 是否為偶數，目前 n 是 {n} | @2 [continue] 條件判斷，n={n}，已熟悉，跳過 @layout sidebar:50 open:container
            n = n / 2;      //@ @guide n={n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:50 open:container
        } else {            //@ @guide n={n} @tts [next] n 是奇數，執行 3n+1 @layout sidebar:50 open:container
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] n 是奇數，乘以 3 再加 1，n 變成 {n} @layout sidebar:50 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n={n} 放進序列尾端 @layout sidebar:55 open:container
    }
    return 0;   //@ @guide 序列={sequence} @tts [continue] n 已經變成 1，迴圈結束，最終序列是 {sequence} @layout sidebar:60 open:container close:locals
}