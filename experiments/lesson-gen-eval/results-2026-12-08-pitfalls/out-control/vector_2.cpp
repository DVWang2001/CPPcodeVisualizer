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
    int n = arr.size();         //@ @guide 陣列長度 n={n} @tts [next] 先算出陣列長度，n 等於 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪排序 | @2 [next] 第 {i} 輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：第 {j} 次比較 @tts [next] 開始內層迴圈，第 {j} 次比較 | @2 [next] 這一輪比完了，看還有沒有下一輪 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide 比較 {arr[j]} 與 {arr[j + 1]} @tts [next] 比較第 {j} 格 {arr[j]} 與第 {j + 1} 格 {arr[j + 1]} | @2 [next] 繼續比較 @layout sidebar:50 open:container
                swap(arr[j], arr[j + 1]);   //@ @guide {arr} @tts [next] {arr[j]} 比 {arr[j + 1]} 大，交換兩格 | @2 [next] 交換完畢 @layout sidebar:50 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};    //@ @guide {arr} @tts [next] 準備陣列，目前內容是 {arr} @layout sidebar:50 open:container
    bubbleSort(arr);    //@ @guide {arr} @tts [step-in] 開始泡沫排序，進入 bubbleSort 函式 | @2 [next] 排序結束，回到 main @layout sidebar:50 open:container callgraph
    cout << "排序後：";   //@ @guide {arr} @tts [next] 排序完成，準備輸出結果 @layout sidebar:50 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 逐個輸出陣列元素 @layout sidebar:50 open:container
    cout << endl;   //@ @guide {arr} @tts [next] 換行 @layout sidebar:50 open:container
    return 0;   //@ @guide {arr} @tts [continue] 程式結束，最終結果是 {arr} @layout sidebar:50 open:container
}