#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先宣告 n，初值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一個數字 @layout open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把起始的 {n} 放進 sequence @layout open:container
    while (n != 1) {   //@ @guide {n} @tts [next] 進入迴圈，只要 n 不等於 1 就繼續 | @2 [next] 回到迴圈條件，n={n}，看看還要不要繼續 @layout open:container
        if (n % 2 == 0) {  //@ @guide {n} @tts [next] 判斷 n={n} 是否為偶數 | @2 [next] 回到條件判斷，n={n}，繼續判斷 @layout open:container
            n = n / 2;     //@ @guide {n} @tts [next] n 是偶數，除以 2，變成 {n} @layout open:container
        } else {   //@ @guide {n} @tts [next] n 是奇數，走到 else 分支 @layout open:container
            n = 3 * n + 1; //@ @guide {n} @tts [next] 算 3n+1，變成 {n} @layout open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新的 {n} 放進 sequence @layout open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] 迴圈結束，n 已經變成 1，整個 sequence 就是 {sequence} @layout sidebar:60 open:container
}