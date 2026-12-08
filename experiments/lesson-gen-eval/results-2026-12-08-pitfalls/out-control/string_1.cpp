#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide 左指標 left={left} @tts [next] 左指標從 0 開始 @layout sidebar:40 open:locals
    int right = s.length() - 1;   //@ @guide 右指標 right={right} @tts [next] 右指標從字串最後一個字開始 @layout sidebar:40 open:locals
    
    while (left < right) {   //@ @guide 左={left} 右={right} @tts [next] 左指標 {left} 小於右指標 {right}，繼續比對 | @2 [next] 左={left} 右={right}，這一輪還沒結束
        if (s[left] != s[right]) {   //@ @guide 比對 s[{left}] 與 s[{right}] @tts [next] 比對第 {left} 個字與第 {right} 個字 | @2 [next] 比對第 {left} 個字與第 {right} 個字
            return false;   //@ @guide 回傳 false ← 字不相等 @tts [next] 兩個字不相等，這不是回文，回傳 false @layout sidebar:30 close:locals
        }
        left++;   //@ @guide left 變成 {left} @tts [next] 左指標右移一格 @layout sidebar:40 open:locals
        right--;   //@ @guide right 變成 {right} @tts [next] 右指標左移一格 @layout sidebar:40 open:locals
    }
    return true;   //@ @guide 回傳 true ← 左右指標相遇，所有字都相等 @tts [next] 左右指標相遇，所有對應的字都相等，回傳 true @layout sidebar:30 close:locals
}

int main() {
    string s;   //@ @guide 宣告字串 s @tts [next] 宣告一個字串 s，準備讀取輸入 @layout sidebar:40 open:locals
    while (cin >> s) {   //@ @guide 讀入字串 s={s} @tts [next] 讀入一個字串，內容是 {s} | @2 [next] 再讀入下一個字串，內容是 {s} @layout sidebar:40 open:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide 呼叫 isPalindrome({s}) @tts [step-in] 呼叫 isPalindrome({s})，進入函式檢查 @layout sidebar:50 open:callgraph,locals
        else cout << "No" << endl;   //@ @guide 呼叫 isPalindrome({s}) @tts [step-in] 呼叫 isPalindrome({s})，進入函式檢查 @layout sidebar:50 open:callgraph,locals
    }
    return 0;   //@ @guide 程式結束 @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:30 close:locals
}