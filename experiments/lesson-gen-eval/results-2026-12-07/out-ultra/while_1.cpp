#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;  //@ @guide 宣告 n，初值 {n} @tts [next] 我們宣告 n，初值是 {n} @layout sidebar:40 open:container
    vector<int> sequence;  //@ @tts [next] 宣告一個空向量 sequence，用來記錄每一步的數值 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide 將起始值 {n} 放入 sequence @tts [next] 先把起始值 {n} 放進 sequence @layout sidebar:55 open:container
    while (n != 1) {  //@ @guide 迴圈條件：n != 1，目前 n={n} @tts [next] 進入迴圈，檢查 n 是否等於 1，目前 n 是 {n} | @2 [next] 繼續下一圈，n={n} @layout sidebar:55 open:container
        if (n % 2 == 0) {  //@ @guide 判斷 n 是否為偶數，n={n} @tts [next] 判斷 n 是否為偶數，目前 n 是 {n} | @2 [next] 判斷 n={n} 是否為偶數 @layout sidebar:55 open:container
            n = n / 2;  //@ @guide n 為偶數，更新 n = {n} @tts [next] n 是偶數，除以 2 變成 {n} @layout sidebar:55 open:container
        } else {  //@ @tts [next] n 是奇數 @layout sidebar:55 open:container
            n = 3 * n + 1;  //@ @guide n 為奇數，更新 n = {n} @tts [next] n 是奇數，乘 3 加 1 變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n);  //@ @guide 將新的 n={n} 放入 sequence，目前內容：{sequence} @tts [next] 把新的 n={n} 放進 sequence，目前 sequence 有 {sequence.size()} 個元素 @layout sidebar:55 open:container
    }
    return 0;  //@ @guide 迴圈結束，sequence 完整內容：{sequence} @tts [continue] 迴圈結束，n 變成 1，Collatz 序列完成，sequence 完整內容是 {sequence} @layout sidebar:60 open:container
}