#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先宣告 n，初值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;   //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一個數字 @layout sidebar:55 open:container close:locals
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n 放進 sequence，這是起始數字 @layout sidebar:55 open:container close:locals
    while (n != 1) {        //@ @guide n={n} @tts [next] 檢查 n 是否等於 1，如果不等於就繼續迴圈 | @2 [next] 這一圈結束，回來檢查 n={n} 是不是還不等於 1 @layout sidebar:50 open:container close:locals
        if (n % 2 == 0) {   //@ @guide n={n} @tts [next] 判斷 n 是偶數還是奇數，n 除以 2 的餘數是 {n % 2} | @2 [next] 回來再判斷一次，n={n} @layout sidebar:50 open:container close:locals
            n = n / 2;      //@ @guide n={n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:50 open:container close:locals
        } else {            //@ @guide n={n} @tts [next] n 是奇數，執行 3n+1 @layout sidebar:50 open:container close:locals
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] n 變成 3 倍 n 加 1，等於 {n} @layout sidebar:50 open:container close:locals
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n={n} 放進 sequence 尾端 @layout sidebar:55 open:container close:locals
    }
    return 0;           //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，sequence 裡記錄了完整的數列 @layout sidebar:60 open:container close:locals
}