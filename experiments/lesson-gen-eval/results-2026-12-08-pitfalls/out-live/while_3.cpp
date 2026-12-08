#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide {n} @tts [next] 宣告 n，初值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;   //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄數列 @layout sidebar:55 open:container close:locals
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n 放進 sequence，這是數列的第一個數字 @layout sidebar:55 open:container close:locals
    while (n != 1) {        //@ @guide {n} @tts [next] 判斷 n 是否等於 1，如果不等於就進入迴圈繼續計算 | @2 [next] 這一圈做完了，回來再檢查 n 是否等於 1 @layout sidebar:55 open:container close:locals
        if (n % 2 == 0) {   //@ @guide {n} @tts [next] 檢查 n 是偶數還是奇數 @layout sidebar:55 open:container close:locals
            n = n / 2;      //@ @guide {n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:55 open:container close:locals
        } else {            //@ @guide {n} @tts [next] n 是奇數，執行 3n+1 @layout sidebar:55 open:container close:locals
            n = 3 * n + 1;  //@ @guide {n} @tts [next] n 是奇數，3 倍再加 1，n 變成 {n} @layout sidebar:55 open:container close:locals
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n 放進 sequence @layout sidebar:55 open:container close:locals
    }
    return 0;               //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，數列完整，程式結束 @layout sidebar:60 open:container close:locals
}