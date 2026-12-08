#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide left={left} right={right} @tts [next] 宣告左右指標，left 從 0 開始，right 從最後一個字元開始 @layout sidebar:50 open:container close:locals
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] right 設為字串長度減 1，也就是最後一個字元的索引 @layout sidebar:50 open:container close:locals
    
    while (left < right) {      //@ @guide left={left} right={right} @tts [next] 只要左右指標沒有相遇，就繼續比對 | @2 [next] 這一輪比對完了，看左右指標是否已經相遇 @layout sidebar:50 open:container close:locals
        if (s[left] != s[right]) {    //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比對第 {left} 個字元與第 {right} 個字元是否相同 | @2 [next] 比對完這一組，看是否繼續 @layout sidebar:50 open:container close:locals
            return false;   //@ @guide 回傳 false ← s[left] != s[right] @tts [next] 兩個字元不同，這不是回文，回傳 false @layout sidebar:50 open:container close:locals
        }
        left++; right--;    //@ @guide left={left} right={right} @tts [next] 字元相同，左右指標向中間收縮 | @2 [next] 指標繼續收縮 @layout sidebar:50 open:container close:locals
    }
    return true;    //@ @guide 回傳 true ← 左右指標相遇，所有字元都相同 @tts [next] 左右指標相遇，沒有發現不同的字元，這是回文，回傳 true @layout sidebar:50 open:container close:locals
}

int main() {
    string s;       //@ @guide s={s} @tts [next] 宣告字串 s，準備讀取輸入 @layout sidebar:40 open:container close:locals
    while (cin >> s) {      //@ @guide s={s} @tts [next] 讀入一個字串 s | @2 [next] 讀入下一個字串 @layout sidebar:40 open:container close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome(s)，判斷這個字串是不是回文 | @2 [next] 判斷完畢，輸出結果 @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;    //@ @guide s={s} @tts [next] 不是回文，輸出 No @layout sidebar:50 open:callgraph,container close:locals
    }
    return 0;   //@ @guide 程式結束 @tts [continue] 所有輸入都處理完畢，程式結束 @layout sidebar:40 open:watch_table close:container
}