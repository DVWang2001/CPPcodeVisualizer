#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 宣告 n，初值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，準備記錄每一個數字 @layout sidebar:55 open:container close:locals
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n={n} 放進 sequence，這是起點 @layout sidebar:55 open:container close:locals
    while (n != 1) {   //@ @guide n={n} @tts [next] 判斷 n 是否等於 1，目前 n={n} | @2 [next] 這一圈結束，回來再判斷 n={n} @layout sidebar:50 open:container close:locals
        if (n % 2 == 0) {   //@ @guide n={n} @tts [next] 檢查 n 是否為偶數，目前 n={n} | @2 [next] 回到條件判斷，n={n} @layout sidebar:50 open:container close:locals
            n = n / 2;      //@ @guide n={n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:50 open:container close:locals
        } else {            //@ @guide n={n} @tts [next] n 是奇數，執行 3n+1，n 變成 {n} @layout sidebar:50 open:container close:locals
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] n 是奇數，3×{n}+1，n 變成 {n} @layout sidebar:50 open:container close:locals
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n={n} 加進 sequence，目前序列是 {sequence} @layout sidebar:55 open:container close:locals
    }
    return 0;          //@ @guide n={n} {sequence} @tts [continue] n 已經變成 1，迴圈結束，最終序列是 {sequence}，程式結束 @layout sidebar:60 open:container close:locals
}