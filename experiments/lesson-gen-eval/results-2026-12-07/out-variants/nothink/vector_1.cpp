#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();  //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度存進 n，這裡 n={n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {  //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide 內層迴圈：從左走到右，目前比較第 {j} 個 @tts [next] 開始比較，目前看第 {j} 個 | @2 [next] 這一輪走完了，看還有沒有下一輪 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]:orange} {arr[j+1]:lime} 相鄰兩格比一比 @tts [next] 第 {j} 個數字 {arr[j]} 跟右邊的 {arr[j+1]} 比，看誰比較大 | @2 [next] 繼續往右比 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);  //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} 前面比後面大，交換兩格 @tts [next] {arr[j]} 比 {arr[j+1]} 大，順序不對，交換兩格 @layout pop:arr:lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide {arr} 陣列初始內容 @tts [next] 陣列 arr 初始內容是 {arr} @layout sidebar:50 open:container close:locals
    bubbleSort(arr);  //@ @guide {arr} 呼叫泡沫排序 @tts [step-in] 現在呼叫泡沫排序，讓我們進去看看 @layout sidebar:50 open:container,callgraph
    cout << "排序後：";  //@ @guide {arr} 排序完成 @tts [next] 排序結束，回到 main @layout sidebar:50 open:container
    for (int x : arr) cout << x << " ";  //@ @guide {arr} 輸出結果 @tts [next] 把排序好的陣列印出來 @layout sidebar:50 open:container
    cout << endl;  //@ @guide {arr} 換行 @tts [next] 換行 @layout sidebar:50 open:container
    return 0;  //@ @guide {arr} 程式結束 @tts [continue] 排序完成，程式結束 @layout sidebar:50 open:container
}