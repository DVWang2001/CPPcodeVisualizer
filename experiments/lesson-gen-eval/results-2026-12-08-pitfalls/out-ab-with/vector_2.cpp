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
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度存進 n，這次要排 {n} 個數字 @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪，把最大的數字推到最右邊 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：第 {j} 次比較 @tts [next] 開始這一輪的比較，從左到右走 | @2 [next] 這一輪走完了，看還有沒有下一輪 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide 比較 {arr[j]} 與 {arr[j + 1]} @tts [next] 看左邊的 {arr[j]} 比右邊的 {arr[j + 1]} 大嗎 | @2 [next] 比較結束，看還有沒有下一組 @layout sidebar:50 open:container
                swap(arr[j], arr[j + 1]);   //@ @guide {arr} @tts [next] {arr[j]} 比 {arr[j + 1]} 大，交換兩格 | @2 [next] 這兩格順序正確，不交換 @layout sidebar:50 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide {arr} @tts [next] 準備要排序的陣列：{arr} @layout sidebar:50 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫 bubbleSort#blue] @tts [step-in] 呼叫泡沫排序，進入函式看內部 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";   //@ @guide {arr} @tts [next] 排序結束，回到 main，準備印出結果 @layout sidebar:50 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出每個元素：{arr} @layout sidebar:50 open:container
    cout << endl;   //@ @guide {arr} @tts [next] 換行，排序結果全部印完 @layout sidebar:50 open:container
    return 0;   //@ @guide @tts [continue] 程式結束 @layout sidebar:50 open:container
}