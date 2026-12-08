#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;   //@ @guide [函式入口#blue] s={s} left={left} right={right} @tts [step-in] 進入 isPalindrome，字串是 {s}，先把左右指標都放在兩端 @layout sidebar:50 open:callgraph close:container
    int right = s.length() - 1;   //@ @guide s={s} left={left} right={right} @tts [next] 右指標指到字串最後一個字，索引是 {right}
    
    while (left < right) {   //@ @guide s={s} left={left} right={right} @tts [next] 只要左還沒碰到右，就繼續比對 | @2 [next] 這一輪比對完了，看還有沒有下一輪
        if (s[left] != s[right]) {   //@ @guide s={s} left={left} right={right} s[left]={s[left]} s[right]={s[right]} @tts [next] 比對第 {left} 個字 {s[left]} 跟第 {right} 個字 {s[right]} | @2 [next] 這一輪比對完了，繼續往中間縮
            return false;   //@ @guide [不對稱#red] s={s} left={left} right={right} @tts [next] 兩個字不一樣，不是回文，回傳 false @layout sidebar:50 open:callgraph
        }
        left++;   //@ @guide s={s} left={left} right={right} @tts [next] 左指標往右移一格，變成 {left}
        right--;   //@ @guide s={s} left={left} right={right} @tts [next] 右指標往左移一格，變成 {right}
    }
    return true;   //@ @guide [回傳#green] s={s} left={left} right={right} @tts [next] 左右指標已經碰面，沒有找到不一樣的字，回傳 true @layout sidebar:50 open:callgraph
}

int main() {
    string s;   //@ @guide s={s} @tts [next] 準備讀入字串 @layout sidebar:40 open:callgraph
    while (cin >> s) {   //@ @guide s={s} @tts [next] 讀入一個字串 {s} | @2 [next] 又讀到一個新字串 {s}，繼續判斷
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome({s})，看看是不是回文 | @2 [step-in] 再次呼叫 isPalindrome({s}) @layout sidebar:50 open:callgraph
        else cout << "No" << endl;   //@ @guide s={s} @tts [next] 不是回文，輸出 No
    }
    return 0;   //@ @guide [程式結束] @tts [continue] 所有輸入都處理完了，程式結束 @layout sidebar:40 open:callgraph
}