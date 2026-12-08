#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 進入 isPalindrome，先把 left 設為 0，right 設為字串長度減一 @layout sidebar:50 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 現在等於字串長度減一，也就是最後一個字元的索引 @layout sidebar:50 open:callgraph,container close:locals
    
    while (left < right) {      //@ @guide [迴圈條件#orange] left={left} right={right} @tts [next] 只要 left 小於 right，就繼續比對兩端字元 | @2 [next] left={left} right={right}，這一輪還要繼續比對 | @5 [continue] left 已經不小於 right，迴圈結束 @layout sidebar:50 open:callgraph,container close:locals
        if (s[left] != s[right]) {      //@ @guide [比對#red] s[left]={s[left]} s[right]={s[right]} @tts [next] 比對第 {left} 個字元和第 {right} 個字元，看是否相同 | @2 [next] s[left]={s[left]} s[right]={s[right]}，兩端字元不同，直接回傳 false @layout sidebar:50 open:callgraph,container close:locals
            return false;   //@ @guide [回傳#red] result ← false @tts [next] 兩端字元不同，這不是回文，回傳 false @layout sidebar:40 open:callgraph close:container
        }
        left++;     //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 字元相同，left 往右移一格，right 往左移一格，繼續往中間比對 | @2 [next] left={left} right={right}，繼續往中間收縮 @layout sidebar:50 open:callgraph,container close:locals
        right--;    //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] right 往左移一格 @layout sidebar:50 open:callgraph,container close:locals
    }
    return true;    //@ @guide [回傳#green] result ← true @tts [next] 迴圈結束都沒找到不同的字元，這是回文，回傳 true @layout sidebar:40 open:callgraph close:container
}

int main() {
    string s;       //@ @guide [讀取#blue] s={s} @tts [continue] 讀入一個字串 @layout sidebar:40 open:callgraph close:container
    while (cin >> s) {      //@ @guide [讀取#blue] s={s} @tts [next] 讀入字串 s={s}，準備判斷是否為回文 | @2 [next] 讀入下一個字串 s={s} @layout sidebar:40 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷#blue] s={s} @tts [step-in] 呼叫 isPalindrome(s)，看看 s={s} 是不是回文 | @2 [step-in] 再次呼叫 isPalindrome(s)，s={s} @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;    //@ @guide [判斷#blue] s={s} @tts [next] s={s} 不是回文，輸出 No @layout sidebar:40 open:callgraph close:container
    }
    return 0;   //@ @guide [結束] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph close:container
}