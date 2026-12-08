#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 先把兩個指標設好，left 從 0 開始，right 從字串最後一個字開始 @layout sidebar:45 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 等於字串長度減 1，也就是最後一個字的索引 @layout sidebar:45 open:callgraph,container close:locals
    
    while (left < right) {  //@ @guide [迴圈條件#orange] left={left} right={right} s={s} @tts [next] 只要 left 還小於 right，就繼續比對兩端的字 | @2 [next] left={left} right={right}，這一輪還要繼續比對 @layout sidebar:45 open:callgraph,container close:locals
        if (s[left] != s[right]) {  //@ @guide [比對#red] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字跟第 {right} 個字，看是不是一樣 | @2 [next] 第 {left} 個字跟第 {right} 個字，繼續比對 @layout sidebar:45 open:callgraph,container close:locals
            return false;   //@ @guide [不對稱#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩個字不一樣，這不是回文，回傳 false @layout sidebar:45 open:callgraph,container close:locals
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] left 往右移一格 @layout sidebar:45 open:callgraph,container close:locals
        right--;  //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] right 往左移一格，繼續往中間靠 @layout sidebar:45 open:callgraph,container close:locals
    }
    return true;  //@ @guide [結束#green] 回傳 true ← 左右指標相遇，所有配對都相等 @tts [next] 左右指標已經相遇，每一對字都一樣，這是回文，回傳 true @layout sidebar:45 open:callgraph,container close:locals
}

int main() {
    string s;     //@ @guide [讀取#blue] s={s} @tts [continue] 讀進一個字串 s @layout sidebar:45 open:callgraph,container close:locals
    while (cin >> s) {  //@ @guide [讀取#blue] s={s} @tts [next] 讀進一個字串 s={s} | @2 [next] 又讀進一個字串 s={s} @layout sidebar:45 open:callgraph,container close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷#blue] s={s} @tts [step-in] 呼叫 isPalindrome(s)，看看 s 是不是回文 | @2 [step-in] 再次呼叫 isPalindrome(s)，s={s} @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;   //@ @guide [判斷#blue] s={s} @tts [next] isPalindrome(s) 傳回 false，輸出 No @layout sidebar:45 open:callgraph,container close:locals
    }
    return 0;   //@ @guide [結束#green] @tts [continue] 所有輸入都處理完了，程式結束 @layout sidebar:45 open:callgraph,container close:locals
}