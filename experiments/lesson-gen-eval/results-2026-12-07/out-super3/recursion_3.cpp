// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [base case#green] n={n} @tts [next] 進入 fib，n={n}。n 小於等於 1，直接回傳 n，這是遞迴的終止條件 @layout sidebar:50 open:callgraph close:container
        result = n;   //@ @tts [next] 把 n 存進 result，準備回傳 @layout sidebar:50 open:callgraph close:container
        return result;   //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result}，遞迴往回走 @layout sidebar:50 open:callgraph close:container
    }
    if (memo[n] >= 0) {  //@ @guide [查表命中#blue] n={n} memo[n]={memo[n]} @tts [next] memo[{n}] 已經有值了，直接查表回傳，不再往下展開 @layout sidebar:50 open:callgraph close:container
        result = memo[n];   //@ @tts [next] 把查表得到的值存進 result @layout sidebar:50 open:callgraph close:container
        return result;   //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 查表回傳 {result}，這個子問題不用再算 @layout sidebar:50 open:callgraph close:container
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#red] fib({n-1}) @tts [step-in] 先算左邊的子問題 fib({n-1}) @layout sidebar:50 open:callgraph close:container
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#red] fib({n-2}) @tts [step-in] 左邊算完了，現在算右邊的子問題 fib({n-2}) @layout sidebar:50 open:callgraph close:container
    result = a + b;   //@ @tts [next] 把兩個子問題的答案相加，存進 result @layout sidebar:50 open:callgraph close:container
    memo[n] = result;   //@ @tts [next] 把結果存進 memo[{n}]，這樣以後查表就不用再算一次 @layout sidebar:50 open:callgraph close:container
    return result;   //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 兩邊子問題都算出來了，{a} 加上 {b} 等於 {result}，存進 memo[{n}] 後回傳 @layout sidebar:50 open:callgraph close:container
}
int main() {
    int total = fib(6);  //@ @guide [主呼叫#green] fib(6) @tts [step-in] 從 main 呼叫 fib(6)，開始遞迴計算 @layout sidebar:50 open:callgraph close:container
    std::cout << total << std::endl;  //@ @guide 答案 = {total} @tts [next] 最終答案是 {total}，印出來 @layout sidebar:50 open:callgraph close:container
    return 0;   //@ @guide 程式結束 @tts [continue] 程式執行完畢 @layout sidebar:50 open:callgraph close:container
}