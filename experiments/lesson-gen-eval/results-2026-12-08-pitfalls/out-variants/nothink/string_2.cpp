#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 先把左右指標都設好，left 從 0 開始，right 從字串最後一個字開始 @layout sidebar:45 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 現在是 {right}，也就是字串長度減一 @layout sidebar:45 open:callgraph,container close:locals
    
    while (left < right) {      //@ @guide [迴圈條件#orange] left={left} right={right} s={s} @tts [next] 只要 left 還小於 right，就繼續比對兩端的字 | @2 [next] left={left} right={right}，繼續比對 | @5 [next] left={left} right={right}，快要比對完了 @layout sidebar:50 open:callgraph,container close:locals
        if (s[left] != s[right]) {      //@ @guide [比對字元#red] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字 {s[left]} 和第 {right} 個字 {s[right]}，看是不是一樣 | @2 [next] 比對第 {left} 個字 {s[left]} 和第 {right} 個字 {s[right]} @layout sidebar:50 open:callgraph,container close:locals
            return false;   //@ @guide [不匹配#red] 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩個字不一樣，這不是回文，回傳 false @layout sidebar:40 open:callgraph close:container
        }
        left++;     //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 左指標右移，left 變成 {left} @layout sidebar:45 open:callgraph,container close:locals
        right--;    //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 右指標左移，right 變成 {right} @layout sidebar:45 open:callgraph,container close:locals
    }
    int result = true;    //@ @guide [迴圈結束#green] left={left} right={right} @tts [next] 左右指標已經相遇或交錯，沒有找到不匹配的字 @layout sidebar:45 open:callgraph,container close:locals
    return result;        //@ @guide [回傳#green] 回傳 {result} ← 迴圈正常結束，是回文 @tts [next] 回傳 {result}，這個字串是回文 @layout sidebar:40 open:callgraph close:container
}

int main() {
    string s;     //@ @guide [讀取輸入] s={s} @tts [continue] 讀入一個字串 @layout sidebar:40 open:callgraph close:container
    while (cin >> s) {      //@ @guide [主迴圈] s={s} @tts [next] 讀到字串 {s}，準備判斷 | @2 [next] 讀到字串 {s}，準備判斷 @layout sidebar:45 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷結果] s={s} @tts [step-in] 呼叫 isPalindrome({s})，看看是不是回文 | @2 [next] 呼叫 isPalindrome({s})，看看是不是回文 @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;    //@ @guide [判斷結果] s={s} @tts [next] 不是回文，輸出 No @layout sidebar:40 open:callgraph close:container
    }
    return 0;     //@ @guide [結束] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:30 open:callgraph close:container
}