#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide [初始化] n={n} @tts [next] 我們宣告 n，初值是 {n} @layout sidebar:40 open:container
    vector<int> sequence;  //@ @guide 目前向量內容：{sequence} @tts [next] 目前向量是空的 @layout sidebar:55 open:container close:locals
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n 放進向量尾端 @layout sidebar:55 open:container
    while (n != 1) {  //@ @tts [next] 檢查 n 是否等於 1 @layout sidebar:40 open:container
        if (n % 2 == 0) {  //@ @tts [next] 檢查 n 是否為偶數 @layout sidebar:40 open:container
            n = n / 2;  //@ @guide n 除以 2 後的值 {n} @tts [next] n 除以 2，現在的 n 是 {n} @layout sidebar:40 open:container
        } else {  //@ @tts [next] n 為奇數 @layout sidebar:40 open:container
            n = 3 * n + 1;  //@ @guide n 乘以 3 加 1 後的值 {n} @tts [next] n 乘以 3 加 1，現在的 n 是 {n} @layout sidebar:40 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n 放進向量尾端 @layout sidebar:55 open:container
    }
    return 0;      //@ @tts [continue] 迴圈結束，繼續執行結束 @layout sidebar:60 open:watch_table
}