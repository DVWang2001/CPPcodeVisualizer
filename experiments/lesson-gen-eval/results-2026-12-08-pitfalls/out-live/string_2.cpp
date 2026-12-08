#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [函式入口#blue] @tts [step-in] 進入判斷函式，字串長度是 {s.length()} | @2 [next] 回到這一行，，right={right} @layout sidebar:50 open:callgraph
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] 設定右指標 right={right}，準備從兩端往中間比 @layout sidebar:50 open:callgraph
    
    while (left < right) {   //@ @guide left={left} right={right} @tts [next] 迴圈條件：left={left} 小於 right={right} 嗎？ | @2 [next] 這一輪迴圈結束，left={left}，right={right}，檢查是否繼續 @layout sidebar:50 open:callgraph
        if (s[left] != s[right]) {   //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比較兩端字元：s[{left}]={s[left]} 與 s[{right}]={s[right]} | @2 [next] 比較兩端字元：s[{left}]={s[left]} 與 s[{right}]={s[right]} @layout sidebar:50 open:callgraph
            return false;   //@ @guide [回傳#red] false @tts [next] 兩端字元不相同，不是回文，回傳 false @layout sidebar:50 open:callgraph
        }
        left++;   //@ @guide left={left} right={right} @tts [next] 左指標右移，left 變成 {left} @layout sidebar:50 open:callgraph
        right--;   //@ @guide left={left} right={right} @tts [next] 右指標左移，right 變成 {right} @layout sidebar:50 open:callgraph
    }
    return true;   //@ @guide [回傳#green] true ← 兩端字元全部比對完沒有不相同 @tts [next] 迴圈結束，兩端字元全部比對完沒有不相同，回傳 true @layout sidebar:50 open:callgraph
}

int main() {
    string s;   //@ @guide s={s} @tts [continue] @layout sidebar:40 open:callgraph
    while (cin >> s) {   //@ @guide s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 讀入下一個字串 s={s} @layout sidebar:40 open:callgraph
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome({s})，判斷這個字串是不是回文 | @2 [next] 回到 main，isPalindrome({s}) 判斷完畢 @layout sidebar:50 open:callgraph
        else cout << "No" << endl;   //@ @guide s={s} @tts [next] 不是回文，輸出 No @layout sidebar:50 open:callgraph
    }
    return 0;   //@ @guide [程式結束] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph
}