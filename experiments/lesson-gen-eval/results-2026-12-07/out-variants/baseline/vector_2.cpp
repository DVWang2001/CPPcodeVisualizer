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
    int n = arr.size();         //@ @guide [進入 bubbleSort#blue] n={n} arr={arr} @tts [next] 進入泡沫排序，陣列長度 n 是 {n}，目前陣列內容是 {arr} @layout sidebar:55 open:container,callgraph close:locals
    for (int i = 0; i < n; i++) {  //@ @guide [外層迴圈#green] i={i} n={n} @tts [next] 開始一輪從左到右的掃描 | @2 [next] 這一輪結束，檢查還需要不需要下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide [內層迴圈#green] j={j} i={i} @tts [next] 從左到右比較相鄰兩格 | @2 [next] 繼續比較下一組 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide [比較#blue] arr[j]={arr[j]} arr[j+1]={arr[j+1]} @tts [next] 比較 arr[j]={arr[j]} 和 arr[j+1]={arr[j+1]}，前面比較大嗎？ | @2 [next] 已經比過這一組，繼續下一個 @layout sidebar:45 open:container
                swap(arr[j], arr[j + 1]);  //@ @guide arr[j]={arr[j]} arr[j+1]={arr[j+1]} @tts [next] arr[j] 比 arr[j+1] 大，交換它們 @layout sidebar:55 open:container pop:arr
            }
        }
    }
}  //@ @guide arr={arr} @tts [step-out] bubbleSort 執行完畢，回到 main，陣列現在是 {arr} @layout sidebar:50 open:callgraph,container

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide arr={arr} @tts [next] 宣告陣列 arr，初始內容是 {arr} @layout sidebar:55 open:container,callgraph
    bubbleSort(arr);  //@ @guide [呼叫 bubbleSort#red] arr={arr} @tts [step-in] 呼叫 bubbleSort(arr)，進入排序函式 | @2 [next] bubbleSort 回來了，arr 現在是 {arr} @layout sidebar:50 open:callgraph,container
    cout << "排序後：";  //@ @tts [next] 印出標題「排序後：」 @layout sidebar:30 close:container
    for (int x : arr) cout << x << " ";  //@ @guide x={x} arr={arr} @tts [next] 印出陣列元素 x={x} | @2 [next] 繼續印出下一個元素 @layout sidebar:40 open:container
    cout << endl;  //@ @tts [next] 換行 @layout sidebar:30 close:container
    return 0;  //@ @tts [continue] 排序完成，程式結束 @layout sidebar:60 open:watch_table
}  //@ @tts [continue] main 函式結束，程式退出 @layout sidebar:60 open:watch_table