#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [回文判斷#blue] left={left} right={right} @tts [next] 進入 isPalindrome，先把左右指標設到兩端 @layout sidebar:50 open:callgraph close:locals
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] right 指到字串最後一個字元，索引是 {right}
    
    while (left < right) {      //@ @guide left={left} right={right} @tts [next] 只要左右還沒交錯，就繼續比對 | @2 [next] 左右已經交錯，迴圈結束
        if (s[left] != s[right]) {  //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比對 s[{left}] 與 s[{right}] | @2 [next] 左右兩端字元相同，繼續往中間縮
            return false;   //@ @guide [回傳 false#red] @tts [next] 找到不同的字元，這不是回文，回傳 false @layout open:callgraph
        }
        left++;             //@ @guide left={left} right={right} @tts [next] 左指標右移一格
        right--;            //@ @guide left={left} right={right} @tts [next] 右指標左移一格，繼續下一輪比對
    }
    return true;            //@ @guide [回傳 true#green] @tts [next] 左右都比對完沒有不同，這是回文，回傳 true @layout open:callgraph
}

int main() {
    string s;               //@ @guide [主程式#blue] @tts [next] 進入 main，準備讀入字串 @layout sidebar:40 open:callgraph
    while (cin >> s) {      //@ @guide s={s} @tts [next] 讀入一個字串 s={s} | @2 [next] 繼續讀下一個字串 s={s} @layout open:callgraph
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome(s)，看看 s={s} 是不是回文 | @2 [step-in] 再次呼叫 isPalindrome(s)，s={s} @layout sidebar:50 open:callgraph
        else cout << "No" << endl;    //@ @guide s={s} @tts [next] s={s} 不是回文，輸出 No | @2 [next] s={s} 不是回文，輸出 No @layout open:callgraph
    }
    return 0;               //@ @guide [程式結束#green] @tts [continue] 沒有更多輸入了，程式結束 @layout sidebar:60 open:callgraph
}