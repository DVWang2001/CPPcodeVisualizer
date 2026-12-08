#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先把 n 設為 6，這就是要開始的數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;   //@ @guide {sequence} @tts [next] 建立一個空向量，用來記錄每一步的數字 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 先把起始的 {n} 放進序列裡 @layout sidebar:55 open:container
    while (n != 1) {        //@ @guide n={n} @tts [next] 只要 n 還不等於 1，就繼續迴圈 | @2 [next] 這一圈結束，檢查 n 還是不是 1
        if (n % 2 == 0) {   //@ @guide n={n} @tts [next] 判斷 n 是偶數還是奇數 | @2 [next] 這一圈判斷完，繼續看下一個條件
            n = n / 2;      //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} @layout sidebar:55 open:container
        } else {            //@ @guide n={n} @tts [next] n 不是偶數，進入奇數分支 @layout sidebar:55 open:container
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] n 是奇數，乘以 3 再加 1，變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 {n} 加進序列 @layout sidebar:55 open:container
    }
    return 0;               //@ @guide {sequence} @tts [continue] n 終於變成 1，迴圈結束，序列就是 {sequence} @layout sidebar:60 open:container
}