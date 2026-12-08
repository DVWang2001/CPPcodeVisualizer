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
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度記下來，n 等於 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：第 {j} 次比較 @tts [next] 開始內層迴圈，第 {j} 次比較 | @2 [next] 這次比較結束，看還有沒有下一次 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]} 與 {arr[j+1]} 比較 @tts [next] 比較 {arr[j]} 與 {arr[j+1]}，前面比較大嗎？ | @2 [next] 比較結束，看結果 @layout sidebar:50 open:container
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]} 與 {arr[j+1]} 交換 @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換它們 @layout sidebar:50 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide {arr} @tts [next] 宣告陣列 arr，內容是 {arr} @layout sidebar:50 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫 bubbleSort#blue] @tts [step-in] 呼叫 bubbleSort，讓我們進入看看 @layout sidebar:50 open:container,callgraph
    cout << "排序後：";   //@ @guide {arr} @tts [next] 排序結束，回到 main，輸出結果 @layout sidebar:50 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 逐個輸出陣列內容 @layout sidebar:50 open:container
    cout << endl;   //@ @guide {arr} @tts [next] 換行，結束 @layout sidebar:50 open:container
    return 0;   //@ @guide {arr} @tts [continue] 程式結束 @layout sidebar:50 open:container
}