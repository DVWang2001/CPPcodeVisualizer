#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;  //@ @guide 宣告 n，初值 {n} @tts [next] 我們宣告 n，初值是 {n} @layout sidebar:40 open:container
    vector<int> sequence;  //@ @tts [next] 宣告一個空向量 sequence，用來記錄每一步的數值 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide 將初始值 {n} 放入 sequence，目前內容：{sequence} @tts [next] 先把初始值 {n} 放進 sequence，目前內容是 {sequence} @layout sidebar:55 open:container
    while (n != 1) {  //@ @tts [next] 進入 while 迴圈，檢查 n 是否不等於 1，目前 n={n} | @2 [next] 繼續下一圈，目前 n={n}
        if (n % 2 == 0) {  //@ @tts [next] 判斷 n 是否為偶數，目前 n={n} | @2 [next] 判斷 n={n} 是否為偶數
            n = n / 2;  //@ @guide n 除以 2，新值 n={n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:55 open:container
        } else {  //@ @tts [next] n 是奇數
            n = 3 * n + 1;  //@ @guide n 變為 3n+1，新值 n={n} @tts [next] n 是奇數，變為 3n+1，n 變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n);  //@ @guide 將新值 {n} 放入 sequence，目前內容：{sequence} @tts [next] 把新的 n={n} 放進 sequence，目前內容是 {sequence} @layout sidebar:55 open:container
    }
    return 0;  //@ @guide 程式結束，最終 sequence：{sequence} @tts [continue] 迴圈結束，n 已變為 1，最終序列是 {sequence} @layout sidebar:60 open:container
}