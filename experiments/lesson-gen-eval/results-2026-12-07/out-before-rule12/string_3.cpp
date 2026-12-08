#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide 左指標 left={left}，右指標 right={right} @tts [next] 設定左指標為 0，右指標為字串長度減一 @layout sidebar:50 open:container
    int right = s.length() - 1;   //@ @guide 左指標 left={left}，右指標 right={right} @tts [next] 右指標指向字串最後一個字元 @layout sidebar:50 open:container
    
    while (left < right) {      //@ @guide 左指標 left={left}，右指標 right={right}，字串 s={s} @tts [next] 進入迴圈，檢查 left < right | @2 [next] 繼續檢查，left={left}，right={right} @layout sidebar:50 open:container
        if (s[left] != s[right]) {  //@ @guide 比較 s[{left}] 與 s[{right}] @tts [next] 比較第 {left} 個字元與第 {right} 個字元 | @2 [next] 繼續比較，left={left}，right={right} @layout sidebar:50 open:container
            return false;   //@ @guide 回傳 false ← s[{left}] != s[{right}] @tts [next] 兩個字元不同，這不是回文，回傳 false @layout sidebar:50 open:container
        }
        left++;   //@ @guide 左指標 left={left}，右指標 right={right} @tts [next] 左指標右移一格 @layout sidebar:50 open:container
        right--;  //@ @guide 左指標 left={left}，右指標 right={right} @tts [next] 右指標左移一格 @layout sidebar:50 open:container
    }
    return true;  //@ @guide 回傳 true ← 左右指標相遇，所有字元都配對成功 @tts [next] 左右指標相遇，沒有發現不匹配的字元，這是回文，回傳 true @layout sidebar:50 open:container
}

int main() {
    string s;     //@ @guide 字串 s={s} @tts [next] 宣告字串 s @layout sidebar:50 open:container
    while (cin >> s) {    //@ @guide 字串 s={s} @tts [continue] 讀取下一個字串 @layout sidebar:50 open:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide 字串 s={s} @tts [step-in] 呼叫 isPalindrome(s)，判斷是否為回文 @layout sidebar:50 open:callgraph,container
        else cout << "No" << endl;    //@ @guide 字串 s={s} @tts [next] 不是回文，輸出 No @layout sidebar:50 open:container
    }
    return 0;   //@ @guide 程式結束 @tts [continue] 所有輸入處理完畢，程式結束 @layout sidebar:50 open:container
}