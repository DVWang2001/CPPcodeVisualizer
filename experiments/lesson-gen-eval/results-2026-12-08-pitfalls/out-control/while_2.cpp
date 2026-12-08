#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide [初始化] n={n} @tts [next] 我們先把 n 設為 6，這就是要開始的數字 @layout sidebar:50 open:container close:locals
    vector<int> sequence;  //@ @guide {sequence} @tts [next] 建立一個空向量，用來記錄每一步的數字 @layout sidebar:55 open:container close:locals
    sequence.push_back(n); //@ @guide {sequence} @tts [next] 把起始的 {n} 放進序列裡 @layout sidebar:55 open:container close:locals
    while (n != 1) {   //@ @guide [迴圈條件] n={n} @tts [next] 只要 n 還不等於 1，就繼續下一步 | @2 [next] 這一輪結束了，檢查 n={n} 是不是還不等於 1 @layout sidebar:50 open:container close:locals
        if (n % 2 == 0) {  //@ @guide [判斷] n={n} @tts [next] 檢查 n={n} 是不是偶數 | @2 [next] 再檢查一次，n={n} @layout sidebar:50 open:container close:locals
            n = n / 2;     //@ @guide n={n} @tts [next] n 是偶數，除以 2，變成 {n} @layout sidebar:55 open:container close:locals
        } else {         //@ @guide [否分支] n={n} @tts [next] n 是奇數，換另一條路 @layout sidebar:50 open:container close:locals
            n = 3 * n + 1; //@ @guide n={n} @tts [next] n 是奇數，算 3 倍 n 加 1，變成 {n} @layout sidebar:55 open:container close:locals
        }
        sequence.push_back(n); //@ @guide {sequence} @tts [next] 把這一步算出來的 {n} 記錄進序列 @layout sidebar:55 open:container close:locals
    }
    return 0;          //@ @guide [結束] 序列={sequence} @tts [continue] n 已經變成 1，迴圈結束，最終序列是 {sequence} @layout sidebar:60 open:container close:locals
}