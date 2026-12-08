#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化#blue] left={left} right={right} @tts [next] 先把兩個指標設好：left 指向開頭，right 指向結尾 @layout sidebar:50 open:callgraph,container close:locals
    int right = s.length() - 1;   //@ @guide [初始化#blue] left={left} right={right} @tts [next] right 指向字串最後一個字元，索引是 s.length()-1，也就是 {right} @layout sidebar:50 open:callgraph,container close:locals
    
    while (left < right) {   //@ @guide [迴圈條件#green] left={left} right={right} s[left]={s[left]} s[right]={s[right]} @tts [next] 檢查 left 是否還小於 right，目前 left={left}，right={right} | @2 [next] 這一輪繼續，left={left}，right={right} @layout sidebar:50 open:callgraph,container close:locals
        if (s[left] != s[right]) {   //@ @guide [比對#orange] s[left]={s[left]} s[right]={s[right]} @tts [next] 比較兩端字元：s[left] 是 {s[left]}，s[right] 是 {s[right]} | @2 [next] 繼續比較，s[left]={s[left]}，s[right]={s[right]} @layout sidebar:50 open:callgraph,container close:locals
            return false;   //@ @guide [不對稱#red] 回傳 false ← s[left] != s[right] @tts [next] 兩端字元不同，這不是回文，回傳 false @layout sidebar:50 open:callgraph,container close:locals
        }
        left++;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 字元相同，left 往右移一格，right 往左移一格，繼續往中間收 @layout sidebar:50 open:callgraph,container close:locals
        right--;   //@ @guide [縮小範圍#green] left={left} right={right} @tts [next] 繼續往中間收，現在 left={left}，right={right} | @2 [next] 繼續收縮，left={left}，right={right} @layout sidebar:50 open:callgraph,container close:locals
    }
    return true;   //@ @guide [結束#green] 回傳 true ← 所有對稱字元都相同 @tts [next] 左右指標相遇，沒有發現不同的字元，這是回文，回傳 true @layout sidebar:50 open:callgraph,container close:locals
}

int main() {
    string s;   //@ @guide [讀取輸入] s={s} @tts [continue] 讀取一個字串 @layout sidebar:50 open:callgraph,container close:locals
    while (cin >> s) {   //@ @guide [主迴圈] s={s} @tts [next] 讀入字串 s={s} | @2 [next] 繼續讀入下一個字串 s={s} @layout sidebar:50 open:callgraph,container close:locals
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide [判斷#blue] s={s} @tts [step-in] 呼叫 isPalindrome(s)，檢查 s={s} 是否為回文 | @2 [step-in] 再次呼叫 isPalindrome(s)，s={s} @layout sidebar:50 open:callgraph,container close:locals
        else cout << "No" << endl;   //@ @guide [輸出結果] s={s} @tts [next] 不是回文，輸出 No | @2 [next] 不是回文，輸出 No @layout sidebar:50 open:callgraph,container close:locals
    }
    return 0;   //@ @guide [結束] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:50 open:callgraph,container close:locals
}