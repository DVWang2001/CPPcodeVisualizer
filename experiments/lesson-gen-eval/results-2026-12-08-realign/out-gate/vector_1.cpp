// 教案：泡沫排序（Bubble Sort）—— 相鄰兩個比一比，比錯順序就交換
//
// 核心動作只有一個：從左走到右，每次看相鄰兩格，前面比後面大就交換。
// 走完一輪，最大的數字一定會被「推」到最右邊；走 n 輪整個陣列就排好了。
// 陣列故意用 3 個數字，走一輪半就能看完一次交換、一次不交換、排序完成。
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度存進 n，這次要排 {n} 個數字 @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide [外層迴圈#blue] i={i} @tts [next] 開始第 {i} 輪，每輪把最大的數字推到最右邊 | @2 [next] 這一輪結束了，看還有沒有下一輪
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide [內層迴圈#blue] j={j} @tts [next] 從左邊開始，逐格比較相鄰兩格 | @2 [next] 這一輪走完了，看還有沒有下一格
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]:orange} {arr[j+1]:lime} @tts [next] 比較第 {j} 格 {arr[j]} 與第 {j+1} 格 {arr[j+1]}，前面比後面大嗎 | @2 [next] 比完這一組，看還有沒有下一組
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:orange} {arr[j+1]:lime} @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換兩格 | @2 [next] 不用交換，順序已經正確
            }
        }
    }   //@ @guide [泡沫排序結束] {arr} @tts [next] 外層迴圈跑完，排序結束 @layout sidebar:55 open:container
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide [初始陣列] {arr} @tts [next] 準備要排序的陣列是 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫泡沫排序] {arr} @tts [step-in] 現在呼叫泡沫排序，進入函式看看內部 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";   //@ @guide [輸出結果] {arr} @tts [next] 排序結束，輸出結果 @layout sidebar:40 open:container
    for (int x : arr) cout << x << " ";   //@ @guide [輸出每個元素] {arr} @tts [next] 逐個印出陣列裡的數字 @layout sidebar:40 open:container
    cout << endl;   //@ @guide [換行] {arr} @tts [next] 換行，輸出結束 @layout sidebar:40 open:container
    return 0;   //@ @guide [程式結束] {arr} @tts [continue] 程式執行完畢 @layout sidebar:40 open:container
}