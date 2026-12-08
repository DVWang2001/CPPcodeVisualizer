#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;         //@ @guide [初始化] left={left} right={right} @tts [next] 先把左右指標都設好，left 從開頭，right 從結尾 @layout sidebar:50 open:locals close:container
    int right = s.length() - 1;   //@ @guide left={left} right={right} @tts [next] right 指向字串最後一個字，索引是 {right} @layout sidebar:50 open:locals close:container
    
    while (left < right) {      //@ @guide left={left} right={right} @tts [next] 只要 left 還沒跟 right 相遇，就繼續比對 | @2 [next] 這一圈比對完，看看還要不要繼續 @layout sidebar:50 open:locals close:container
        if (s[left] != s[right]) {      //@ @guide s[left]={s[left]} s[right]={s[right]} @tts [next] 比對第 {left} 個字跟第 {right} 個字，看看是不是一樣 | @2 [next] 繼續比對下一對 @layout sidebar:50 open:locals close:container
            return false;   //@ @guide [結果] 不是回文 @tts [next] 找到不一樣的字，這個字串不是回文，直接回傳 false @layout sidebar:50 open:locals close:container
        }
        left++;     //@ @guide left={left} right={right} @tts [next] 左指標往右移一格 @layout sidebar:50 open:locals close:container
        right--;    //@ @guide left={left} right={right} @tts [next] 右指標往左移一格 @layout sidebar:50 open:locals close:container
    }
    return true;    //@ @guide [結果] 是回文 @tts [next] 左右指標都相遇了，沒有找到不一樣的字，回傳 true @layout sidebar:50 open:locals close:container
}

int main() {
    string s;       //@ @guide s={s} @tts [next] 準備讀入一個字串 @layout sidebar:40 open:locals close:container
    while (cin >> s) {      //@ @guide s={s} @tts [next] 讀入字串：{s} | @2 [next] 繼續讀下一個字串 @layout sidebar:40 open:locals close:container
        if (isPalindrome(s)) cout << "Yes" << endl;   //@ @guide s={s} @tts [step-in] 呼叫 isPalindrome({s})，看看是不是回文 | @2 [next] 回到 main，輸出結果 @layout sidebar:50 open:callgraph,locals close:container
        else cout << "No" << endl;    //@ @guide s={s} @tts [next] 不是回文，輸出 No @layout sidebar:50 open:callgraph,locals close:container
    }
    return 0;   //@ @guide [結束] @tts [continue] 所有輸入都處理完了，程式結束 @layout sidebar:40 open:locals close:container
}