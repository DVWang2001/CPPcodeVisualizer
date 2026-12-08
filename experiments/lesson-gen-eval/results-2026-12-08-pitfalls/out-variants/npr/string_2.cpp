#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [檢查回文#blue] left={left} right={right} s={s} @tts [next] 進入 isPalindrome，left 從 0 開始，right 從最後一個字開始 @layout sidebar:50 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [檢查回文#blue] left={left} right={right} s={s} @tts [next] right 設為字串長度減 1，也就是最後一個字的索引 @layout sidebar:50 open:callgraph,container close:locals
    
    while (left < right) {   //@ @guide [檢查回文#blue] left={left} right={right} s={s} @tts [next] 只要 left 小於 right，就繼續比對兩端字元 | @2 [next] 這一輪比對完了，看還有沒有下一輪 @layout sidebar:50 open:callgraph,container close:locals
        if (s[left] != s[right]) {   //@ @guide [檢查回文#blue] left={left} right={right} s={s} @tts [next] 比對第 {left} 個字跟第 {right} 個字，看是不是一樣 | @2 [next] 繼續比對下一對 @layout sidebar:50 open:callgraph,container close:locals
            return false;   //@ @guide [檢查回文#blue] left={left} right={right} s={s} @tts [next] 兩端字元不同，這不是回文，回傳 false @layout sidebar:50 open:callgraph,container close:locals
        }
        left++;   //@ @guide [檢查回文#blue] left={left} right={right} s={s} @tts [next] left 往右移一格 @layout sidebar:50 open:callgraph,container close:locals
        right--;   //@ @guide [檢查回文#blue] left={left} right={right} s={s} @tts [next] right 往左移一格 @layout sidebar:50 open:callgraph,container close:locals
    }
    return true;   //@ @guide 回傳 {true} ← 迴圈正常結束，沒有發現不匹配的字元 @tts [next] 回傳 true，確認這是回文 @layout sidebar:50 open:callgraph,container close:locals
}

int main() {
    string s;   //@ @guide [主程式#green] s={s} @tts [next] 進入 main，準備讀入字串 @layout sidebar:40 open:callgraph close:container
    while (cin >> s) {   //@ @guide [主程式#green] s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 繼續讀下一個字串 @layout sidebar:40 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [主程式#green] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [step-in] 繼續檢查下一個字串 @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;   //@ @guide [主程式#green] s={s} @tts [next] s={s} 不是回文，輸出 No @layout sidebar:40 open:callgraph close:container
    }
    return 0;   //@ @guide [主程式#green] s={s} @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph close:container
}