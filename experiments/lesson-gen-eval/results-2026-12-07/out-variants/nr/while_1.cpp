#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先把 n 設為 6，這就是要開始的數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一步的數字 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把起始數字 {n} 放進 sequence，這是第一個數字 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide n={n} @tts [next] 判斷 n 是否等於 1，目前 n 是 {n} | @2 [next] 這一圈結束後回來檢查，n 還是 {n}，還不等於 1 @layout sidebar:50 open:container
        if (n % 2 == 0) {   //@ @guide n={n} @tts [next] 檢查 n 是否為偶數，目前 n 是 {n} | @2 [next] 回來檢查下一個 n，目前 n 是 {n} @layout sidebar:50 open:container
            n = n / 2;      //@ @guide n={n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:50 open:container
        } else {            //@ @guide n={n} @tts [next] n 是奇數，執行 3n+1，n 變成 {n} @layout sidebar:50 open:container
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] n 是奇數，執行 3n+1，n 變成 {n} @layout sidebar:50 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把這次算出的 n={n} 加進 sequence @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，sequence 裡記錄了完整的數列 @layout sidebar:60 open:container close:locals
}