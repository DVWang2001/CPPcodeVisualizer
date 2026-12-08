#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化] left={left} right={right} @tts [next] 宣告 left 與 right，分別指向字串開頭與結尾 @layout sidebar:40 open:locals close:container
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] right 指向最後一個字元，索引是 {right} @layout sidebar:40 open:locals close:container
    
    while (left < right) {      //@ @guide [迴圈條件] left={left} right={right} @tts [next] 只要 left 小於 right，就繼續比對兩端字元 | @2 [next] left={left} right={right}，繼續比對下一對
        if (s[left] != s[right]) {      //@ @guide [比對] s[{left}]={s[left]} s[{right}]={s[right]} @tts [next] 比對第 {left} 個字元與第 {right} 個字元，看是否相同 | @2 [next] 第 {left} 與 {right} 個字元，繼續比對下一對
            return false;   //@ @guide [不匹配] 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩個字元不同，這不是回文，回傳 false @layout sidebar:30 close:container
        }
        left++;     //@ @guide left={left} right={right} @tts [next] 左指標右移，右指標左移，縮小比對範圍 @layout sidebar:40 open:locals close:container
        right--;    //@ @guide left={left} right={right} @tts [next] 左指標右移，右指標左移，縮小比對範圍 @layout sidebar:40 open:locals close:container
    }
    return true;    //@ @guide [結束] 回傳 true ← 所有字元兩兩相等 @tts [next] 左右指標相遇，所有字元都相同，這是回文，回傳 true @layout sidebar:30 close:container
}

int main() {
    string s;       //@ @guide [讀取] s={s} @tts [continue] 讀入一個字串 @layout sidebar:40 open:container
    while (cin >> s) {      //@ @guide [迴圈] s={s} @tts [next] 讀入字串 s={s}，準備判斷是否為回文 | @2 [next] 讀入下一個字串 s={s}，繼續判斷 @layout sidebar:40 open:container
        if (isPalindrome(s)) cout << "Yes" << endl;     //@ @guide [判斷] s={s} @tts [step-in] 呼叫 isPalindrome({s})，判斷這個字串是否為回文 | @2 [step-in] 再次呼叫 isPalindrome({s})，判斷字串 s={s} @layout sidebar:50 open:callgraph,container
        else cout << "No" << endl;      //@ @guide [輸出] s={s} @tts [next] 不是回文，輸出 No | @2 [next] 不是回文，輸出 No @layout sidebar:40 open:container
    }
    return 0;   //@ @guide [結束] @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:30 close:container
}