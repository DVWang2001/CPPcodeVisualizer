#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;  //@ @guide 宣告 n，初值 {n} @tts [next] 我們宣告 n，初值是 {n} @layout sidebar:40 open:container
    vector<int> sequence;  //@ @tts [next] 宣告一個空向量 sequence，用來記錄每一步的數值 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide 將初始值 {n} 放入 sequence，目前內容：{sequence} @tts [next] 先把初始值 {n} 放進 sequence，目前內容是 {sequence} @layout sidebar:55 open:container
    while (n != 1) {  //@ @guide 迴圈條件：n={n} @tts [next] 只要 n 不等於 1 就繼續 | @2 [next] 檢查 n={n}，還不等於 1，繼續跑 @layout sidebar:55 open:container
        if (n % 2 == 0) {  //@ @guide 判斷 n={n} 是否為偶數 @tts [next] n={n} 是偶數嗎？ | @2 [next] n={n} 是偶數，執行 n=n/2 @layout sidebar:55 open:container
            n = n / 2;  //@ @guide n 變為 {n} @tts [next] n 除以 2，變成 {n} @layout sidebar:55 open:container
        } else {  //@ @guide n={n} 為奇數 @tts [next] n={n} 是奇數，執行 n=3*n+1 @layout sidebar:55 open:container
            n = 3 * n + 1;  //@ @guide n 變為 {n} @tts [next] 3 乘 {n} 加 1，變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n);  //@ @guide 將 {n} 放入 sequence，目前內容：{sequence} @tts [next] 把新的 n={n} 放進 sequence，目前內容是 {sequence} @layout sidebar:55 open:container
    }
    return 0;  //@ @guide 程式結束，完整序列：{sequence} @tts [continue] 迴圈結束，n 已變成 1，完整序列是 {sequence}，程式結束 @layout sidebar:60 open:container
}