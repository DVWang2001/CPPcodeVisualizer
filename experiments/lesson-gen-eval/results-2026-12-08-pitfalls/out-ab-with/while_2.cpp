#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide n={n} @tts [next] 我們先把 n 設為 6，這就是要開始的數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量，用來記錄每一步的數字 @layout sidebar:50 open:container close:locals
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 先把起始的 6 放進序列 @layout sidebar:50 open:container close:locals
    while (n != 1) {   //@ @guide n={n} @tts [next] 只要 n 還不等於 1，就繼續算下一步 | @2 [next] 回到條件判斷，n={n}，看看要不要繼續 @layout sidebar:50 open:container close:locals
        if (n % 2 == 0) {  //@ @guide n={n} @tts [next] 檢查 n 是偶數還是奇數 | @2 [next] 再次檢查，n={n} @layout sidebar:50 open:container close:locals
            n = n / 2;     //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} @layout sidebar:50 open:container close:locals
        } else {           //@ @guide n={n} @tts [next] n 不是偶數，走到 else 分支 @layout sidebar:50 open:container close:locals
            n = 3 * n + 1; //@ @guide n={n} @tts [next] n 是奇數，乘以 3 再加 1，變成 {n} @layout sidebar:50 open:container close:locals
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把剛算出的 {n} 加到序列末尾 @layout sidebar:50 open:container close:locals
    }
    return 0;          //@ @guide 序列={sequence} @tts [continue] n 已經變成 1，迴圈結束，程式執行完畢 @layout sidebar:50 open:container close:locals
}