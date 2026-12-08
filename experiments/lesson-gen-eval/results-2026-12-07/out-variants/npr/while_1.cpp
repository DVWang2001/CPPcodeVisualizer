#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 宣告 n，初始值是 {n} @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量 sequence，用來記錄每一步的數字 @layout sidebar:55 open:container
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把 n={n} 放進 sequence，這是起點 @layout sidebar:55 open:container
    while (n != 1) {   //@ @guide {sequence} @tts [next] 進入迴圈，只要 n 不等於 1 就繼續 | @2 [next] 回到迴圈條件，n={n}，看看還要不要繼續 @layout sidebar:55 open:container
        if (n % 2 == 0) {   //@ @guide {n} @tts [next] 判斷 n={n} 是否為偶數 | @2 [next] 再次判斷，n={n} @layout sidebar:50 open:container
            n = n / 2;      //@ @guide {n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:50 open:container
        } else {            //@ @guide {n} @tts [next] n 是奇數，走另一條分支 @layout sidebar:50 open:container
            n = 3 * n + 1;  //@ @guide {n} @tts [next] n 是奇數，算 3n+1，n 變成 {n} @layout sidebar:50 open:container
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把新的 n={n} 記錄進 sequence @layout sidebar:55 open:container
    }
    return 0;          //@ @guide {sequence} @tts [continue] n 已經等於 1，迴圈結束，程式執行完畢 @layout sidebar:60 open:container
}