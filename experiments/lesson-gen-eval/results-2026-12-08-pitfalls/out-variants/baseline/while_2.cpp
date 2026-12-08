#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide {n} @tts [next] 宣告 n，初始值是 {n} @layout sidebar:50 open:container
    vector<int> sequence;     //@ @guide {sequence} @tts [next] 建立空向量 sequence，準備記錄數列 @layout sidebar:55 open:container close:locals
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 先把起始值 {n} 放進 sequence @layout sidebar:55 open:container
    while (n != 1) {  //@ @guide {n} @tts [next] 進入 while 迴圈，檢查 n 是否等於 1，目前 n 是 {n} | @2 [next] 回到迴圈條件，n 是 {n} @layout sidebar:50 open:container
        if (n % 2 == 0) {  //@ @guide {n} @tts [next] 判斷 n 是否為偶數，目前 n 是 {n} | @2 [next] 再次判斷偶奇，n 是 {n} @layout sidebar:40 open:container
            n = n / 2;  //@ @guide {n} @tts [next] n 是偶數，除以 2，n 變成 {n} @layout sidebar:55 open:container
        } else {
            n = 3 * n + 1;  //@ @guide {n} @tts [next] n 是奇數，乘 3 加 1，n 變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把新的 n 值 {n} 加入 sequence 尾端 @layout sidebar:55 open:container
    }
    return 0;  //@ @guide {n} @tts [next] n 已經等於 1，迴圈結束，程式即將結束 @layout sidebar:40 open:container
}  //@ @guide {sequence} @tts [continue] 程式執行完畢 @layout sidebar:60 open:container