#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先宣告 n，初始值是 {n} @layout sidebar:50 open:container
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量，用來紀錄每一個數字 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把起始的 {n} 放進序列裡 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide {sequence} @tts [next] 進入迴圈，只要 n 不等於 1 就繼續 | @2 [next] 回到迴圈條件，n={n}，看看要不要繼續 @layout sidebar:55 open:container
        if (n % 2 == 0) {   //@ @guide {sequence} @tts [next] 判斷 n 是偶數還是奇數 | @2 [next] 又回到條件判斷，n={n} @layout sidebar:55 open:container
            n = n / 2;      //@ @guide {sequence} @tts [next] n 是偶數，除以 2，n 變成 {n} | @2 [next] 再次進入偶數分支，n={n} @layout sidebar:55 open:container
        } else {            //@ @guide {sequence} @tts [next] n 是奇數，進入另一個分支 | @2 [next] 再次進入奇數分支，n={n} @layout sidebar:55 open:container
            n = 3 * n + 1;  //@ @guide {sequence} @tts [next] n 是奇數，算 3n+1，n 變成 {n} | @2 [next] 再次進入奇數分支，n={n} @layout sidebar:55 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新的 {n} 放進序列尾端 | @2 [next] 又把新的 {n} 放進序列 @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，程式結束 @layout sidebar:60 open:container close:locals
}