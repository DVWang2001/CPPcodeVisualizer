#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 宣告 n，初始值是 {n} @layout sidebar:50 open:container
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量，用來記錄數列 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把 n 放進向量，這是數列的第一個數字 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide {sequence} @tts [next] 進入迴圈，只要 n 不等於 1 就繼續 | @2 [next] 這一輪結束，檢查 n 還是不是 1 @layout sidebar:55 open:container
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 判斷 n 是偶數還是奇數 | @2 [next] 繼續判斷 @layout sidebar:50 open:container
            n = n / 2;     //@ @guide n={n} {sequence} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:55 open:container
        } else {           //@ @tts [next] 進入奇數分支 @layout sidebar:50 open:container
            n = 3 * n + 1; //@ @guide n={n} {sequence} @tts [next] n 是奇數，乘以 3 再加 1，n 變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新的 n 放進向量尾端 @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，程式結束 @layout sidebar:60 open:container
}