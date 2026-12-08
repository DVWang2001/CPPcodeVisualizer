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
    int n = arr.size();  //@ @guide {n} @tts [next] 進入 bubbleSort，陣列長度 n 等於 {n} @layout sidebar:50 open:callgraph close:container
    for (int i = 0; i < n; i++) {  //@ @guide {i} {n} @tts [next] 外層迴圈，目前 i 是 {i} | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:callgraph close:container
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide {j} {i} {n} @tts [next] 內層迴圈，目前 j 是 {j} | @2 [next] 內層這一輪結束，看還有沒有下一個 j @layout sidebar:50 open:callgraph close:container
            if (arr[j] > arr[j + 1]) {  //@ @guide {j} @tts [next] 比較相鄰兩格，arr[j] 與 arr[j+1] | @2 [next] 比較完畢，看是否需要交換 @layout sidebar:50 open:callgraph close:container
                swap(arr[j], arr[j + 1]);  //@ @guide {j} @tts [next] arr[j] 比 arr[j+1] 大，交換這兩個元素 @layout sidebar:50 open:callgraph close:container
            }
        }
    }
}  //@ @tts [next] bubbleSort 執行完畢，回到 main @layout sidebar:50 open:callgraph close:container

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide {arr} @tts [next] 宣告陣列 arr，初始內容是 {arr} @layout sidebar:55 open:container close:callgraph
    bubbleSort(arr);  //@ @guide [呼叫 bubbleSort#blue] {arr} @tts [step-in] 呼叫 bubbleSort，進入函式內部排序 | @2 [next] bubbleSort 結束，回到 main，陣列變成 {arr} @layout sidebar:50 open:callgraph,container
    cout << "排序後：";  //@ @tts [next] 印出排序後的結果 @layout sidebar:55 open:container close:callgraph
    for (int x : arr) cout << x << " ";  //@ @guide {x} @tts [next] 逐個印出陣列裡的數字 | @2 [next] 印完一個