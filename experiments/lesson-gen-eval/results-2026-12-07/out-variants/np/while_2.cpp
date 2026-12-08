#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們從 n={n} 開始，這是哥德巴赫猜想的起始數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;   //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一步的數字 @layout sidebar:55 open:container
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 先把起始數字 {n} 放進序列裡 @layout sidebar:55 open:container
    while (n != 1) {        //@ @guide n={n} @tts [next] 還沒到 1，繼續迴圈 | @2 [continue] 已經到 1，迴圈結束 @layout sidebar:50 open:container
        if (n % 2 == 0) {   //@ @guide n={n} @tts [next] 檢查 n={n} 是偶數還是奇數 | @2 [next] 檢查 n={n}，已經很熟悉，跳過 @layout sidebar:40 open:container
            n = n / 2;      //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 n={n} @layout sidebar:50 open:container
        } else {            //@ @guide n={n} @tts [next] n 是奇數，走 3n+1 分支 @layout sidebar:40 open:container
            n = 3 * n + 1;  //@ @guide n={n} @tts [next] 計算 3×{n}+1，n 變成 {n} @layout sidebar:50 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把這一步的 n={n} 記錄進序列 @layout sidebar:55 open:container
    }
    return 0;               //@ @guide 序列：{sequence} @tts [continue] n 已經等於 1，迴圈結束，程式結束 @layout sidebar:60 open:container close:locals
}