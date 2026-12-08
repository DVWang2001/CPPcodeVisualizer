#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();  //@ @guide [初始化#blue] n={n} @tts [next] 先把陣列長度存進 n，這次是 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {  //@ @guide [外層迴圈#blue] i={i} @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide [內層迴圈#blue] j={j} @tts [next] 這一輪從第 {j} 個位置開始比 | @2 [next] 這一格比完了，看還有沒有下一格 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide [比較#blue] arr[j]={arr[j]} arr[j+1]={arr[j+1]} @tts [next] 比較相鄰兩格：前面 {arr[j]} 跟後面 {arr[j+1]} @layout sidebar:50 open:container
                swap(arr[j], arr[j + 1]);  //@ @guide [交換#red] arr[j]={arr[j]} arr[j+1]={arr[j+1]} @tts [next] 前面比後面大，交換它們 @layout sidebar:50 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide [宣告#blue] arr={arr} @tts [next] 準備要排序的陣列：{arr} @layout sidebar:50 open:container close:locals
    bubbleSort(arr);  //@ @guide [呼叫#blue] arr={arr} @tts [step-in] 開始泡沫排序，進入 bubbleSort 看看 @layout sidebar:50 open:container,callgraph
    cout << "排序後：";  //@ @guide [輸出#blue] arr={arr} @tts [next] 排序結束，回到 main，準備輸出結果 @layout sidebar:50 open:container
    for (int x : arr) cout << x << " ";  //@ @guide [輸出#blue] arr={arr} @tts [next] 把每個數字印出來 @layout sidebar:50 open:container
    cout << endl;  //@ @guide [結束#blue] arr={arr} @tts [next] 換行，排序完成 @layout sidebar:50 open:container
    return 0;  //@ @guide [結束#blue] @tts [continue] 程式結束 @layout sidebar:50 open:container
}