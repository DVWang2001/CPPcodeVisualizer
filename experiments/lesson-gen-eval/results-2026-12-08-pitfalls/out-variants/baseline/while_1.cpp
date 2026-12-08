#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide {n} @tts [next] 宣告 n，初始值是 {n} @layout sidebar:50 open:container
    vector<int> sequence;     //@ @guide {sequence} @tts [next] 建立空的整數向量 sequence @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 先把 n={n} 放入序列 @layout sidebar:55 open:container
    while (n != 1) {  //@ @guide {n} @tts [next] 進入 while 迴圈，檢查 n != 1，目前 n={n} | @2 [next] 繼續檢查 n={n} @layout sidebar:55 open:container
        if (n % 2 == 0) {  //@ @guide {n} @tts [next] 判斷 n={n} 是否為偶數 | @2 [next] 繼續判斷 n={n} @layout sidebar:55 open:container
            n = n / 2;  //@ @guide {n} @tts [next] n 是偶數，n 除以 2，現在 n={n} | @2 [next] n={n} @layout sidebar:55 open:container
        } else {
            n = 3 * n + 1;  //@ @guide {n} @tts [next] n 是奇數，n = 3 * n + 1，現在 n={n} | @2 [next] n={n} @layout sidebar:55 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n={n} 加入序列 | @2 [next] 加入 n={n} @layout sidebar:55 open:container
    }
    return 0;  //@ @guide {n} @tts [next] 迴圈結束，n 已經是 1，回傳 0 @layout sidebar:50 open:container
}  //@ @guide {n} {sequence} @tts [continue] 程式結束，最終序列是 {sequence} @layout sidebar:60 open:container