#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide [初始化] n={n} @tts [next] 我們從 n={n} 開始，這是柯拉茲猜想的起始值 @layout sidebar:50 open:container close:locals
    vector<int> sequence;   //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一步的數字 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把起始值 {n} 放進 sequence，這是序列的第一個數字 @layout sidebar:55 open:container
    while (n != 1) {        //@ @guide {sequence} @tts [next] 進入迴圈，只要 n 不等於 1 就繼續 | @2 [next] 這一圈結束了，檢查 n 是否還不等於 1
        if (n % 2 == 0) {   //@ @guide {n} @tts [next] 判斷 n 是偶數還是奇數，目前 n={n} | @2 [next] 判斷 n={n}，看它是偶數還是奇數
            n = n / 2;      //@ @guide {n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:55 open:container
        } else {            //@ @tts [next] 進入奇數分支
            n = 3 * n + 1;  //@ @guide {n} @tts [next] n 是奇數，乘以 3 再加 1，n 變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n={n} 加到 sequence 尾端 @layout sidebar:55 open:container
    }
    return 0;           //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，序列完整：{sequence} @layout sidebar:60 open:container
}