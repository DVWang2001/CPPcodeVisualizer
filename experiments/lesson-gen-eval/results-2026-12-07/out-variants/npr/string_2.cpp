#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 宣告 left 為 0，right 為字串長度減一，也就是字串的最後一個字 @layout sidebar:50 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] left 指向開頭，right 指向結尾，準備從兩端往中間比對 @layout sidebar:50 open:callgraph,container close:locals
    
    while (left < right) {      //@ @guide [迴圈條件#green] left={left} right={right} s={s} @tts [next] 只要 left 還沒跟 right 相遇，就繼續比對兩端的字 | @2 [next] left={left} right={right}，繼續往中間縮 | @5 [continue] left 已經不小於 right，迴圈結束 @layout sidebar:50 open:callgraph,container close:locals
        if (s[left] != s[right]) {  //@ @guide [比對#orange] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字 {s[left]} 跟第 {right} 個字 {s[right]} 是否相同 | @2 [next] 比對第 {left} 個字跟第 {right} 個字 | @5 [continue] 已經比對完所有字，沒有發現不同 @layout sidebar:50 open:callgraph,container close:locals
            return false;   //@ @guide [回傳#red] 回傳 false ← s[{left}]={s[left]} 與 s[{right}]={s[right]} 不同 @tts [next] 兩端字不同，不是迴文，回傳 false @layout sidebar:50 open:callgraph close:container
        }
        left++;             //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 兩端字相同，left 往右移一格，right 往左移一格，繼續比對內層 | @2 [next] left={left} right={right}，繼續縮小範圍 @layout sidebar:50 open:callgraph,container close:locals
        right--;            //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] left={left} right={right}，繼續往中間靠攏 | @2 [next] left={left} right={right}，繼續往中間靠攏 @layout sidebar:50 open:callgraph,container close:locals
    }
    return true;            //@ @guide [回傳#green] 回傳 true ← 已經比對完所有對稱字，沒有發現不同 @tts [next] 迴圈結束，所有對稱字都相同，回傳 true，這是一個迴文 @layout sidebar:50 open:callgraph close:container
}

int main() {
    string s;               //@ @guide [讀取輸入] s={s} @tts [next] 宣告字串 s，準備讀取輸入 @layout sidebar:40 open:callgraph,container close:locals
    while (cin >> s) {      //@ @guide [讀取輸入] s={s} @tts [next] 讀入一個字串 s={s}，準備判斷是否為迴文 | @2 [next] 讀入下一個字串 s={s} @layout sidebar:40 open:callgraph,container close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷結果] s={s} @tts [step-in] 呼叫 isPalindrome(s)，判斷 s={s} 是否為迴文 | @2 [next] 判斷 s={s} 是否為迴文 @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;    //@ @guide [判斷結果] s={s} @tts [next] s={s} 不是迴文，輸出 No @layout sidebar:50 open:callgraph,container close:locals
    }
    return 0;               //@ @guide [結束] 程式結束 @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph close:container
}