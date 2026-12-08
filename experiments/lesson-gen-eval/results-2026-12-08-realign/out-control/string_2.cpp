#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化] left={left} right={right} @tts [next] 先把左右指標都放到字串兩端，left={left}，right={right} @layout sidebar:50 open:container
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] right 設為字串最後一個字元的索引 {right}
    
    while (left < right) {      //@ @guide left={left} right={right} @tts [next] 只要左右還沒相遇，就繼續比對 | @2 [next] 這一輪比完，看左右是否還沒相遇
        if (s[left] != s[right]) {  //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比較第 {left} 個字元 {s[left]} 與第 {right} 個字元 {s[right]} | @2 [next] 這兩個字元不一樣嗎？
            return false;   //@ @guide [結果] 不是回文 @tts [next] 兩個字元不同，這不是回文，直接回傳 false @layout sidebar:60 open:container
        }
        left++;     //@ @guide left={left} right={right} @tts [next] 左指標右移一格，left 變成 {left}
        right--;    //@ @guide left={left} right={right} @tts [next] 右指標左移一格，right 變成 {right}
    }
    return true;    //@ @guide [結果] 是回文 @tts [next] 左右指標已經相遇，所有字元都配對成功，回傳 true @layout sidebar:60 open:container
}

int main() {
    string s;       //@ @guide s={s} @tts [next] 準備讀入一個字串 @layout sidebar:40 open:container
    while (cin >> s) {      //@ @guide s={s} @tts [next] 讀入字串 s={s} | @2 [next] 讀入下一個字串，s={s}
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 判斷 s={s} 是不是回文 | @2 [step-in] 再判斷下一個字串 s={s}
        else cout << "No" << endl;    //@ @guide s={s} @tts [next] s={s} 不是回文，輸出 No
    }
    return 0;       //@ @guide [結束] @tts [continue] 沒有輸入了，程式結束 @layout sidebar:60 open:watch_table
}