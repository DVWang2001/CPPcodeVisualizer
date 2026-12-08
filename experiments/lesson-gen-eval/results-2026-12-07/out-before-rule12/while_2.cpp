#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先把起始數字設為 {n}，這就是考察的數列 @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量，用來記錄數列的每一項 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把起始數字 {n} 放進向量，這是數列的第一項 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide n={n} @tts [next] 進入迴圈，檢查 n 是否等於 1 | @2 [next] 回到迴圈條件，目前 n={n}，看看要不要繼續 @layout sidebar:55 open:container
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 判斷 n 是偶數還是奇數，目前 n={n} | @2 [next] 再次判斷，n={n} @layout sidebar:55 open:container
            n = n / 2;     //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} @layout sidebar:55 open:container
        } else {           //@ @guide n={n} @tts [next] n 是奇數，乘以 3 再加 1 @layout sidebar:55 open:container
            n = 3 * n + 1; //@ @guide n={n} @tts [next] n 是奇數，3n+1 之後變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新算出的 {n} 放進向量尾端 @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經變成 1，迴圈結束，數列完整了 @layout sidebar:60 open:container
}