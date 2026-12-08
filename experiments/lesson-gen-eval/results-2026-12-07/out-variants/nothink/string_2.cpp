#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [檢查回文#blue] left={left} right={right} @tts [next] 進入 isPalindrome，先把左右指標設到兩端 @layout sidebar:50 open:callgraph close:container
    int right = s.length() - 1;   //@ @guide [檢查回文#blue] left={left} right={right} @tts [next] right 指到字串最後一個字元，索引是 {right}
    
    while (left < right) {      //@ @guide [檢查回文#blue] left={left} right={right} s[left]={s[left]} s[right]={s[right]} @tts [next] 兩端指標還沒相遇，比較 s[{left}] 跟 s[{right}] | @2 [next] 繼續比較下一對 @layout sidebar:50 open:callgraph close:container
        if (s[left] != s[right]) {    //@ @guide [檢查回文#blue] s[left]={s[left]} s[right]={s[right]} @tts [next] 兩邊字元不一樣，不是回文 | @2 [next] 兩邊字元一樣，繼續往中間縮 @layout sidebar:50 open:callgraph close:container
            return false;   //@ @guide [檢查回文#blue] 回傳 false ← s[{left}] != s[{right}] @tts [next] 確定不是回文，回傳 false @layout sidebar:50 open:callgraph close:container
        }
        left++; right--;    //@ @guide [檢查回文#blue] left={left} right={right} @tts [next] 兩邊都一樣，指標往中間縮 | @2 [next] 繼續縮 @layout sidebar:50 open:callgraph close:container
    }
    return true;    //@ @guide [檢查回文#blue] 回傳 true ← 左右指標相遇，所有字元都配對成功 @tts [next] 左右指標相遇，確定是回文，回傳 true @layout sidebar:50 open:callgraph close:container
}

int main() {
    string s;   //@ @tts [continue] @layout sidebar:50 open:callgraph close:container
    while (cin >> s) {    //@ @guide [主程式#green] s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 繼續讀下一個字串 @layout sidebar:50 open:callgraph close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [主程式#green] s={s} @tts [step-in] s={s} 是回文嗎？進入 isPalindrome 檢查 | @2 [next] 已經檢查過，輸出結果 @layout sidebar:50 open:callgraph close:container
        else cout << "No" << endl;    //@ @guide [主程式#green] s={s} @tts [next] s={s} 不是回文，輸出 No | @2 [next] 繼續下一個字串 @layout sidebar:50 open:callgraph close:container
    }
    return 0;   //@ @tts [continue] @layout sidebar:50 open:callgraph close:container
}