#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [函式入口#blue] s={s} @tts [step-in] 進入 isPalindrome，字串 s 是 {s} | @2 [next] 再次進入，s={s} @layout sidebar:50 open:callgraph close:container
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] 設定左右指標，left={left}，right={right} @layout sidebar:50 open:callgraph close:container
    
    while (left < right) {   //@ @guide left={left} right={right} @tts [next] 檢查 left < right，目前 left={left}，right={right} | @2 [next] 繼續檢查，left={left}，right={right} @layout sidebar:50 open:callgraph close:container
        if (s[left] != s[right]) {   //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比較 s[left]={s[left]} 與 s[right]={s[right]} | @2 [next] 再比一次，s[left]={s[left]} 與 s[right]={s[right]} @layout sidebar:50 open:callgraph close:container
            return false;   //@ @guide [不對稱#red] 回傳 false @tts [next] s[left] 與 s[right] 不相等，回傳 false @layout sidebar:50 open:callgraph close:container
        }
        left++;   //@ @guide left={left} right={right} @tts [next] 左指標右移，left={left}，right={right} | @2 [next] 繼續縮小，left={left}，right={right} @layout sidebar:50 open:callgraph close:container
        right--;   //@ @guide left={left} right={right} @tts [next] 右指標左移，left={left}，right={right} | @2 [next] 繼續縮小，left={left}，right={right} @layout sidebar:50 open:callgraph close:container
    }
    return true;   //@ @guide [對稱#green] 回傳 true @tts [next] 左右指標相遇，沒有不對稱，回傳 true @layout sidebar:50 open:callgraph close:container
}

int main() {
    string s;   //@ @guide @tts [next] 準備讀入字串 @layout sidebar:40 open:callgraph close:container
    while (cin >> s) {   //@ @guide s={s} @tts [next] 讀入字串 s={s} | @2 [next] 讀入下一個字串 s={s} @layout sidebar:40 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome({s})，看看是不是迴文 | @2 [next] 再次呼叫 isPalindrome({s}) @layout sidebar:50 open:callgraph close:container
        else cout << "No" << endl;   //@ @guide s={s} @tts [next] 不是迴文，輸出 No @layout sidebar:50 open:callgraph close:container
    }
    return 0;   //@ @guide @tts [continue] 程式結束 @layout sidebar:40 open:callgraph close:container
}