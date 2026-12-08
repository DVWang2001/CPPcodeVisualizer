#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;  //@ @guide 宣告 n，初值 {n} @tts [next] 我們宣告 n，初值是 {n} @layout sidebar:40 open:container
    vector<int> sequence;  //@ @tts [next] 宣告一個空向量 sequence，用來記錄每一步的數值 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide 將初始值 {n} 放入 sequence，目前內容：{sequence} @tts [next] 先把初始值 {n} 放進 sequence，目前內容是 {sequence} @layout sidebar:55 open:container
    while (n != 1) {  //@ @tts [next] 進入迴圈，檢查 n 是否等於 1，目前 n 是 {n} | @2 [next] 迴圈繼續，n 是 {n} | @5 [next] 迴圈繼續，n 是 {n} | @10 [continue] 迴圈即將結束，n 是 {n}
        if (n % 2 == 0) {  //@ @tts [next] n 是 {n}，為偶數，執行 n = n / 2 | @2 [next] n 是 {n}，偶數，除以 2
            n = n / 2;  //@ @guide n 更新為 {n}，sequence 內容：{sequence} @tts [next] n 變成 {n}，放入 sequence，目前內容 {sequence}
        } else {  //@ @tts [next] n 是 {n}，為奇數，執行 n = 3 * n + 1
            n = 3 * n + 1;  //@ @guide n 更新為 {n}，sequence 內容：{sequence} @tts [next] n 變成 {n}，放入 sequence，目前內容 {sequence}
        }
        sequence.push_back(n);  //@ @guide 將 {n} 放入 sequence，目前內容：{sequence} @tts [next] 把 {n} 加到 sequence 尾端，目前內容 {sequence}
    }
    return 0;  //@ @guide 程式結束，最終 sequence：{sequence} @tts [continue] 迴圈結束，n 變成 1，最終序列是 {sequence}，程式結束 @layout sidebar:60 open:container
}