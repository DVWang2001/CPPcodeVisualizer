#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide 左指標 left={left}，右指標 right={right} @tts [next] 設定左指標 left 為 0，右指標 right 為字串長度減一，也就是 {right} @layout sidebar:50 open:container close:locals
    int right = s.length() - 1;   //@ @guide 左指標 left={left}，右指標 right={right} @tts [next] 左指標 left={left}，右指標 right={right}，兩端開始往中間靠攏 @layout sidebar:50 open:container close:locals
    
    while (left < right) {      //@ @guide 左指標 left={left}，右指標 right={right}，字串 s={s} @tts [next] 進入迴圈，檢查 left={left} 是否小於 right={right} | @2 [next] 繼續檢查，left={left}，right={right} @layout sidebar:50 open:container close:locals
        if (s[left] != s[right]) {  //@ @guide 比較 s[{left}] 與 s[{right}] @tts [next] 比較兩端字元，s[{left}] 與 s[{right}] 是否相同 | @2 [next] 繼續比較，s[{left}] 與 s[{right}] @layout sidebar:50 open:container close:locals
            return false;   //@ @guide 回傳 false ← s[{left}] != s[{right}]，不是回文 @tts [next] 兩端字元不同，直接回傳 false，這不是回文 @layout sidebar:40 open:callgraph close:container
        }
        left++;   //@ @guide 左指標 left={left}，右指標 right={right} @tts [next] 左指標往右移一格，left 變成 {left} @layout sidebar:50 open:container close:locals
        right--;  //@ @guide 左指標 left={left}，右指標 right={right} @tts [next] 右指標往左移一格，right 變成 {right} @layout sidebar:50 open:container close:locals
    }
    return true;  //@ @guide 回傳 true ← 所有對稱字元都相同，是回文 @tts [next] 迴圈結束，所有對稱字元都相同，回傳 true @layout sidebar:40 open:callgraph close:container
}

int main() {
    string s;     //@ @guide 讀入字串 s={s} @tts [next] 讀入一個字串 s @layout sidebar:40 open:callgraph close:container
    while (cin >> s) {    //@ @guide 讀入字串 s={s} @tts [next] 讀入字串 s={s} | @2 [next] 繼續讀入下一個字串 s={s} @layout sidebar:40 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide 判斷 s={s} 是否為回文 @tts [step-in] 判斷 s={s} 是否為回文，呼叫 isPalindrome | @2 [next] 回到 main，根據結果輸出 Yes 或 No @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;    //@ @guide 判斷 s={s} 是否為回文 @tts [next] 不是回文，輸出 No @layout sidebar:40 open:callgraph close:container
    }
    return 0;   //@ @guide 程式結束 @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph close:container
}