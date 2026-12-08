#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide left={left} right={right} @tts [next] 宣告左右指標，left 從 0 開始，right 從字串最後一個字開始 @layout sidebar:40 open:container close:locals
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] right 等於字串長度減 1，也就是最後一個字的索引 @layout sidebar:40 open:container close:locals
    
    while (left < right) {      //@ @guide left={left} right={right} @tts [next] 只要 left 還小於 right，就繼續比對兩端字元 | @2 [next] 左右指標已經相遇或交錯，迴圈結束 @layout sidebar:40 open:container close:locals
        if (s[left] != s[right]) {  //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比對第 {left} 個字 {s[left]} 與第 {right} 個字 {s[right]} 是否相同 | @2 [next] 左右兩端字元不同，直接回傳 false @layout sidebar:40 open:container close:locals
            return false;   //@ @guide @tts [next] 兩端字元不同，這不是回文，回傳 false @layout sidebar:40 open:container close:locals
        }
        left++;     //@ @guide left={left} right={right} @tts [next] 左指標向右移動一格 @layout sidebar:40 open:container close:locals
        right--;    //@ @guide left={left} right={right} @tts [next] 右指標向左移動一格 @layout sidebar:40 open:container close:locals
    }
    return true;    //@ @guide @tts [next] 左右指標相遇，所有字元都配對成功，回傳 true @layout sidebar:40 open:container close:locals
}

int main() {
    string s;       //@ @guide s={s} @tts [next] 宣告字串 s，準備讀入輸入 @layout sidebar:40 open:container close:locals
    while (cin >> s) {      //@ @guide s={s} @tts [next] 讀入一個字串 s | @2 [next] 繼續讀下一個字串 @layout sidebar:40 open:container close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查這個字串是不是回文 | @2 [next] isPalindrome 回傳結果，輸出 Yes 或 No @layout sidebar:40 open:callgraph,container close:locals
        else cout << "No" << endl;    //@ @guide s={s} @tts [next] 不是回文，輸出 No @layout sidebar:40 open:callgraph,container close:locals
    }
    return 0;   //@ @guide @tts [continue] 程式結束 @layout sidebar:40 open:callgraph,container close:locals
}