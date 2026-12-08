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
    int n = arr.size();         //@ @guide 陣列長度 n={n} @tts [next] 陣列長度是 {n} @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:55 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：從左走到右，目前比較第 {j} 與第 {j+1} 格 @tts [next] 開始內層迴圈，目前比較第 {j} 與第 {j+1} 格 | @2 [next] 這一輪走完了，看還有沒有下一輪 @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide 比較 {arr[j]} 與 {arr[j+1]} @tts [next] 比較第 {j} 格的 {arr[j]} 與第 {j+1} 格的 {arr[j+1]} | @2 [next] 繼續下一組 @layout sidebar:55 open:container
                swap(arr[j], arr[j + 1]);   //@ @guide 交換後：{arr} @tts [next] 前面比後面大，交換這兩個數字 @layout sidebar:55 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide 初始陣列：{arr} @tts [next] 陣列初始化為 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);   //@ @guide 呼叫 bubbleSort(arr) @tts [step-in] 開始泡沫排序，進入 bubbleSort 函式 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";   //@ @guide 排序完成 @tts [next] 排序完成，輸出結果 @layout sidebar:40 open:container
    for (int x : arr) cout << x << " ";   //@ @guide 輸出：{arr} @tts [next] 印出排序後的陣列 @layout sidebar:40 open:container
    cout << endl;   //@ @guide 排序完成 @tts [next] 換行 @layout sidebar:40 open:container
    return 0;   //@ @guide 程式結束 @tts [continue] 程式結束 @layout sidebar:40 open:container
}