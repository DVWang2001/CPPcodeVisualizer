#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [回文判斷#blue] left={left} right={right} @tts [next] 進入 isPalindrome，left 從 0 開始，right 從最後一個字元開始 @layout sidebar:50 open:callgraph close:locals
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] right 設為字串長度減 1，也就是最後一個字元的索引 @layout sidebar:50 open:callgraph close:locals
    
    while (left < right) {        //@ @guide left={left} right={right} @tts [next] 只要 left 小於 right，就繼續比對兩端字元 | @2 [next] left={left} right={right}，繼續比對下一對 @layout sidebar:50 open:callgraph close:locals
        if (s[left] != s[right]) {    //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比對第 {left} 個字元與第 {right} 個字元，看是否相同 | @2 [next] 第 {left} 個與第 {right} 個字元，繼續比對 @layout sidebar:50 open:callgraph close:locals
            return false;   //@ @guide [結果#red] 回傳 false @tts [next] 兩端字元不同，不是回文，回傳 false @layout sidebar:50 open:callgraph close:locals
        }
        left++; right--;    //@ @guide left={left} right={right} @tts [next] 兩端字元相同，left 往右移一格，right 往左移一格，繼續往中間比對 | @2 [next] left={left} right={right}，繼續往中間比對 @layout sidebar:50 open:callgraph close:locals
    }
    return true;    //@ @guide [結果#green] 回傳 true @tts [next] 左右指標相遇，所有字元都配對成功，回傳 true @layout sidebar:50 open:callgraph close:locals
}

int main() {
    string s;       //@ @guide s={s} @tts [next] 進入 main，準備讀入字串 @layout sidebar:40 open:callgraph close:locals
    while (cin >> s) {      //@ @guide s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 讀入下一個字串 s={s} @layout sidebar:40 open:callgraph close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 判斷 s={s} 是否為回文，呼叫 isPalindrome | @2 [step-in] 判斷下一個字串 s={s}，呼叫 isPalindrome @layout sidebar:50 open:callgraph close:locals
        else cout << "No" << endl;    //@ @guide s={s} @tts [next] s={s} 不是回文，輸出 No @layout sidebar:40 open:callgraph close:locals
    }
    return 0;   //@ @guide [結束#green] 程式結束 @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:40 open:callgraph close:locals
}