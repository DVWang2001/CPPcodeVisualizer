#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 設定左右指標，left 從 0 開始，right 從字串最後一個字開始 @layout sidebar:50 open:container callgraph
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 設為字串長度減 1，也就是最後一個字的索引 @layout sidebar:50 open:container callgraph
    
    while (left < right) {      //@ @guide [迴圈條件#green] left={left} right={right} @tts [next] 檢查 left 是否還小於 right | @2 [next] 左右指標還沒相遇，繼續比對 @layout sidebar:50 open:container callgraph
        if (s[left] != s[right]) {      //@ @guide [比對#orange] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比較第 {left} 個字 {s[left]} 和第 {right} 個字 {s[right]} | @2 [next] 兩個字不一樣，直接回傳 false @layout sidebar:50 open:container callgraph
            return false;   //@ @guide [回傳#red] false @tts [next] 兩個字不同，這不是回文，回傳 false @layout sidebar:50 open:container callgraph
        }
        left++;     //@ @guide [移動指標#green] left={left} right={right} @tts [next] 左指標向右移動一格 @layout sidebar:50 open:container callgraph
        right--;    //@ @guide [移動指標#green] left={left} right={right} @tts [next] 右指標向左移動一格 @layout sidebar:50 open:container callgraph
    }
    return true;    //@ @guide [回傳#green] true @tts [next] 左右指標相遇，所有字都配對成功，回傳 true @layout sidebar:50 open:container callgraph
}

int main() {
    string s;       //@ @guide [讀取輸入] s={s} @tts [continue] 讀入一個字串 s @layout sidebar:40 open:container callgraph
    while (cin >> s) {      //@ @guide [迴圈條件] s={s} @tts [next] 讀入字串 s={s} | @2 [next] 繼續讀下一個字串 @layout sidebar:40 open:container callgraph
        if (isPalindrome(s)) cout << "Yes" << endl;     //@ @guide [判斷結果] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [next] 回到 main，根據結果輸出 Yes 或 No @layout sidebar:50 open:container callgraph
        else cout << "No" << endl;      //@ @guide [判斷結果] s={s} @tts [next] 不是回文，輸出 No @layout sidebar:50 open:container callgraph
    }
    return 0;   //@ @guide [結束] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:container callgraph
}