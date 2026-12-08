#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 教案：泡沫排序（Bubble Sort）—— 相鄰兩個比一比，比錯順序就交換
//
// 核心動作只有一個：從左走到右，每次看相鄰兩格，前面比後面大就交換。
// 走完一輪，最大的數字一定會被「推」到最右邊；走 n 輪整個陣列就排好了。
// 陣列故意用 3 個數字，走一輪半就能看完一次交換、一次不交換、排序完成。
void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [初始化#blue] n={n} @tts [next] 先把陣列長度存進 n，這裡 n={n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束了，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 個與第 {j+1} 個 @tts [next] 開始內層迴圈，這一輪還沒比到最右邊 | @2 [next] 這一輪比完了，看還有沒有下一輪 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]} 與 {arr[j+1]} 比大小 @tts [next] 第 {j} 個數字 {arr[j]} 跟第 {j+1} 個數字 {arr[j+1]} 比，誰比較大？ | @2 [next] 比完了，看要不要交換 @layout sidebar:50 open:container
                swap(arr[j], arr[j + 1]);   //@ @guide {arr} @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換它們 | @2 [next] 不用交換，繼續往右走 @layout sidebar:50 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide [初始陣列#blue] {arr} @tts [next] 準備好陣列，內容是 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫排序#red] {arr} @tts [step-in] 現在呼叫 bubbleSort，進去看排序怎麼做 @layout sidebar:50 open:container,callgraph
    cout << "排序後：";   //@ @guide {arr} @tts [next] 排序結束，回到 main，準備印出結果 @layout sidebar:50 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出每個元素 @layout sidebar:50 open:container
    cout << endl;   //@ @guide {arr} @tts [next] 換行，排序結果全部印完 @layout sidebar:50 open:container
    return 0;   //@ @guide [結束#green] {arr} @tts [continue] 程式結束，最終結果是 {arr} @layout sidebar:60 open:container
}