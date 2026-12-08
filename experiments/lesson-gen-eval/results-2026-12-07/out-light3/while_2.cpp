#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 6;         //@ @guide [初始化] n={n} @tts [next] 我們宣告 n，初值是 {n} @layout sidebar:40 open:container
    vector<int> sequence;  //@ @guide 目前向量內容：{sequence} @tts [next] 目前向量是空的 @layout sidebar:55 open:container close:locals
    sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n={n} 推入向量尾端 @layout sidebar:55 open:container
    while (n != 1) {  //@ @tts [next] 當 n 不等於 1 時繼續 @layout sidebar:50 open:container
        if (n % 2 == 0) {  //@ @tts [next] 如果 n 是偶數 @layout sidebar:60 open:container
            n = n / 2;  //@ @guide {n} @tts [next] n 變成 {n} @layout sidebar:55 open:container
        } else {  //@ @tts [next] 如果 n 是奇數 @layout sidebar:60 open:container
            n = 3 * n + 1;  //@ @guide {n} @tts [next] n 變成 {n} @layout sidebar:55 open:container
        }
        sequence.push_back(n);  //@ @guide {sequence} @tts [next] 把 n={n} 推入向量尾端 @layout sidebar:55 open:container
    }
    return 0;  //@ @guide [結束] 迴圈已結束 n={n} @tts [continue] 程式結束 @layout sidebar:60 open:container close:locals
}