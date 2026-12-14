Trang này sẽ giới thiệu ngắn gọn về kỹ thuật hai con trỏ (Two Pointers).

## Giới thiệu

Hai con trỏ là một kỹ thuật và tư tưởng đơn giản nhưng rất linh hoạt; khi sử dụng độc lập có thể dễ dàng giải quyết một số bài toán nhất định, và khi kết hợp với các thuật toán khác cũng mang lại nhiều công dụng đa dạng.

Đúng như tên gọi, hai con trỏ là việc sử dụng đồng thời hai con trỏ: trên cấu trúc dãy số hoặc danh sách liên kết thì trỏ tới vị trí, còn trên cấu trúc cây hoặc đồ thị thì trỏ tới nút, thông qua việc di chuyển cùng chiều hoặc ngược chiều để duy trì và thống kê thông tin.

Tiếp theo, chúng ta sẽ xem xét một số cách sử dụng cụ thể của kỹ thuật hai con trỏ.

## Duy trì thông tin đoạn

Nếu không kết hợp với các cấu trúc dữ liệu khác, mô hình đơn giản nhất của việc dùng hai con trỏ để duy trì thông tin đoạn là duy trì những thông tin có tính đơn điệu nhất định và dễ dàng xử lý khi thêm hoặc xóa một phần tử, chẳng hạn như tổng các số dương, tích các số nguyên dương, v.v.

### Ví dụ 1

???+ note "Ví dụ 1 [leetcode 713. Subarray Product Less Than K](https://leetcode-cn.com/problems/subarray-product-less-than-k/)"
    Cho một mảng số nguyên dương $\mathit{nums}$ có độ dài $n$ và một số nguyên $k$, hãy tìm số lượng mảng con liên tiếp trong mảng đó có tích nhỏ hơn $k$.
    
    Trong đó, $1 \leq n \leq 3 \times 10^4, 1 \leq nums[i] \leq 1000, 0 \leq k \leq 10^6$.

#### Quá trình

Đặt hai con trỏ lần lượt là $l, r$, ngoài ra đặt thêm một biến $\mathit{tmp}$ để lưu tích của tất cả các số trong đoạn $[l, r]$. Ban đầu cả $l, r$ đều ở vị trí ngoài cùng bên trái. Trước tiên, dịch chuyển $r$ sang phải cho đến lần đầu tiên phát hiện $\mathit{tmp} \geq k$, lúc này cố định $r$ và dịch chuyển $l$ sang phải cho đến khi $\mathit{tmp} \lt k$. Khi đó, với mỗi $r$, $l$ chính là biên trái xa nhất mà nó có thể mở rộng tới. Nhờ tính đơn điệu của tích các số nguyên dương, lúc này số lượng đoạn có đầu mút phải là $r$ thỏa mãn điều kiện đề bài là $r - l + 1$ đoạn.

#### Cài đặt

```cpp
int numSubarrayProductLessThanK(vector<int>& nums, int k) {
  long long ji = 1ll, ans = 0;
  int l = 0;
  for (int i = 0; i < nums.size(); ++i) {
    ji *= nums[i];
    while (l <= i && ji >= k) ji /= nums[l++];
    ans += i - l + 1;
  }
  return ans;
}
```

Việc sử dụng hai con trỏ để duy trì thông tin đoạn cũng có thể kết hợp với các cấu trúc dữ liệu khác như mảng hiệu (Difference Array), hàng đợi đơn điệu, cây phân đoạn (Segment Tree), cây phân đoạn bền bỉ (Persistent Segment Tree), v.v. Ngoài ra, một thuật toán khác cũng lồng ghép kỹ thuật hai con trỏ là Mo's Algorithm: trong Mo's Algorithm, sau khi sắp xếp ngoại tuyến các truy vấn, thông thường cũng dùng hai con trỏ để ghi nhận đoạn hiện tại cần xử lý, và cập nhật dần thông tin đoạn theo từng bước di chuyển của con trỏ.

### Ví dụ 2

Tiếp theo, hãy xem một bài toán ví dụ sử dụng hai con trỏ trên cây kết hợp với mảng hiệu trên cây:

???+ note "Ví dụ 2 [luogu P3066 Running Away From the Barn G](https://www.luogu.com.cn/problem/P3066)"
    Cho một cây có gốc gồm $n$ đỉnh, các cạnh có trọng số, các nút được đánh số từ 1 đến $n$, nút số 1 là gốc của cây. Cho thêm một tham số $t$. Với mỗi nút $u$ trên cây, hãy tính xem trong cây con của $u$ có bao nhiêu nút thỏa mãn khoảng cách từ nút đó đến $u$ không lớn hơn $t$. Giới hạn dữ liệu: $1 \leq n \leq 2 \times 10^5, 1 \leq t \leq 10^{18}, 1 \leq p_i \lt i, 1 \leq w_i \leq 10^{12}$.

#### Quá trình

Bắt đầu từ gốc, dùng DFS duyệt toàn bộ cây, sử dụng một ngăn xếp để lưu chuỗi cây từ gốc đến nút hiện tại. Đặt một con trỏ $u$ trỏ tới nút hiện tại, con trỏ còn lại $p$ trỏ tới nút có độ sâu nhỏ nhất trong số các nút có khoảng cách tới $u$ không lớn hơn $t$. Lưu lại khoảng cách tới gốc, mỗi lần dùng tìm kiếm nhị phân để xác định $p$. Lúc này $u$ đóng góp 1 đơn vị cho tất cả các nút trên đường đi từ $p$ đến $u$, có thể dùng mảng hiệu trên cây để ghi nhận.  
Lưu ý không thể di chuyển $p$ một cách vét cạn trực tiếp, nếu không độ phức tạp thời gian có thể bị suy biến thành $O(n^2)$.

### Bài tập

[leetcode 1438. Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode-cn.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/)

## Khớp dãy con

???+ note "Ví dụ 3 [leetcode 524. Longest Word in Dictionary through Deleting](https://leetcode-cn.com/problems/longest-word-in-dictionary-through-deleting/)"
    Cho một chuỗi $s$ và một mảng chuỗi $\mathit{dictionary}$ làm từ điển, hãy tìm và trả về chuỗi dài nhất trong từ điển sao cho chuỗi đó có thể thu được bằng cách xóa một số ký tự trong $s$.

### Quá trình

Dạng bài này yêu cầu khớp chuỗi $s$ với chuỗi $t$, kiểm tra xem $t$ có phải là dãy con của $s$ hay không. Để giải quyết vấn đề này, chỉ cần đặt hai con trỏ: một con trỏ $i$ ở vị trí bắt đầu của $s$, và một con trỏ $j$ ở vị trí bắt đầu của $t$. Nếu $s[i] = t[j]$, điều đó cho thấy vị trí thứ $j$ của $t$ đã tìm được ký tự tương ứng đầu tiên trong $s$ và có thể tiếp tục kiểm tra phần phía sau, do đó tăng đồng thời cả $i$ và $j$ lên 1. Nếu đẳng thức trên không đúng, nghĩa là vị trí thứ $j$ của $t$ vẫn chưa được khớp, nên chỉ tăng $i$ lên 1 để tiếp tục tìm kiếm ở phần phía sau của $s$. Cuối cùng, nếu $j$ đã di chuyển đến vị trí vượt quá cuối chuỗi, chứng tỏ toàn bộ chuỗi đều có thể khớp được, tức là $t$ là một dãy con của $s$; ngược lại thì không phải.

### Cài đặt

```cpp
string findLongestWord(string s, vector<string>& dictionary) {
  sort(dictionary.begin(), dictionary.end());
  int mx = 0, r = 0;
  string ans = "";
  for (int i = dictionary.size() - 1; i >= 0; i--) {
    r = 0;
    for (int j = 0; j < s.length(); ++j) {
      if (s[j] == dictionary[i][r]) r++;
    }
    if (r == dictionary[i].length()) {
      if (r >= mx) {
        mx = r;
        ans = dictionary[i];
      }
    }
  }
  return ans;
}
```

Phương pháp dùng hai con trỏ trỏ vào các đối tượng khác nhau rồi đối chiếu từng bước như thế này còn có thể áp dụng trong một số bài toán quy hoạch động (DP).

## Tận dụng tính có thứ tự của dãy

Trong nhiều trường hợp, việc sử dụng hai con trỏ trên dãy có thể đạt được mục đích một cách chính xác là nhờ vào một số tính chất của dãy, phổ biến nhất là tận dụng tính có thứ tự của dãy.

???+ note "Ví dụ 4 [leetcode 167. Two Sum II - Input Array Is Sorted](https://leetcode-cn.com/problems/two-sum-ii-input-array-is-sorted/)"
    Cho một mảng số nguyên `numbers` đã được **sắp xếp tăng dần**, hãy tìm hai số trong mảng thỏa mãn tổng của chúng bằng số mục tiêu `target`.

### Quá trình

Dạng bài này cũng là một ứng dụng kinh điển của hai con trỏ. Mặc dù tìm kiếm nhị phân cũng rất thuận tiện, nhưng độ phức tạp thời gian sẽ nhiều hơn một thừa số $\log{n}$, hơn nữa mã nguồn cũng không đủ ngắn gọn.

Tiếp theo, xin giới thiệu cách làm bằng hai con trỏ: vì cần tìm hai số và hai số này không thể ở cùng một vị trí, nên vị trí của chúng chắc chắn là một bên trái, một bên phải. Do tổng hai số cố định, nên số nhỏ trong hai số càng lớn thì số lớn càng nhỏ. Xét các tính chất này, ta có thể tiếp cận chúng từ hai phía.

Trước tiên giả sử đáp án chính là 1 và $n$. Nếu phát hiện $num[1] + num[n] \gt \mathit{target}$, điều đó có nghĩa là ta cần làm cho một trong hai phần tử nhỏ đi, mà $\mathit{num}[1]$ đã không thể nhỏ hơn được nữa, nên ta giảm con trỏ trỏ tới $n$ đi 1 để làm số lớn nhỏ lại.

Tương tự, nếu phát hiện $num[1] + num[n] \lt \mathit{target}$, nghĩa là ta cần làm cho một trong hai phần tử lớn lên, nhưng $\mathit{num}[n]$ đã không thể lớn hơn được nữa, nên tăng con trỏ trỏ tới 1 lên 1 để làm số nhỏ lớn lên.

Tổng quát hóa cho trường hợp chung: nếu lúc này hai con trỏ của chúng ta lần lượt trỏ tại $l, r$ với $l \lt r$, nếu $num[l] + num[r] \gt \mathit{target}$ thì giảm $r$ đi 1; nếu $num[l] + num[r] \lt \mathit{target}$ thì tăng $l$ lên 1. Cứ như vậy, $l$ liên tục dịch sang phải, $r$ liên tục dịch sang trái, cuối cùng cả hai sẽ tiến tới một đáp án.

### Cài đặt

```cpp
vector<int> twoSum(vector<int>& numbers, int target) {
  int r = numbers.size() - 1, l = 0;
  vector<int> ans;
  ans.clear();
  while (l < r) {
    if (numbers[l] + numbers[r] > target)
      r--;
    else if (numbers[l] + numbers[r] == target) {
      ans.push_back(l + 1), ans.push_back(r + 1);
      return ans;
    } else
      l++;
  }
  return ans;
}
```

Trong sắp xếp trộn (Merge Sort), việc hợp nhất hai mảng đã sắp xếp trong thời gian $O(n + m)$ cũng là phương pháp hai con trỏ được sử dụng dựa trên điều kiện đảm bảo tính có thứ tự của mảng.

### Bài tập

[leetcode 15. 3Sum](https://leetcode-cn.com/problems/3sum/)

## Tìm chu trình trong danh sách liên kết đơn

### Quá trình

Cũng có nhiều cách để tìm chu trình trong danh sách liên kết đơn, tuy nhiên phương pháp hai con trỏ nhanh - chậm là một trong những cách ngắn gọn nhất. Sau đây là phần giới thiệu phương pháp này.

Đầu tiên, cả hai con trỏ đều trỏ tới đầu danh sách liên kết. Cho một con trỏ mỗi lần đi 1 bước, con trỏ còn lại mỗi lần đi 2 bước; nếu chúng gặp nhau thì chứng tỏ có chu trình, ngược lại là không có chu trình. Độ phức tạp thời gian là $O(n)$.

Nếu có chu trình, làm thế nào để tìm điểm bắt đầu của chu trình?

Hãy viết ra biểu thức để quan sát: giả sử khi gặp nhau, con trỏ chậm đã đi tổng cộng $k$ bước, và đi được $l$ bước trên chu trình (khi con trỏ nhanh và con trỏ chậm gặp nhau trên chu trình, con trỏ chậm chắc chắn chưa đi hết một vòng). Con trỏ nhanh đã đi $2k$ bước. Gọi độ dài chu trình là $C$, ta có:

$$
\begin{align}
& \ 2 k=n \times C+l+(k-l) \\
& \ k=n \times C \\
\end{align}
$$

Ở lần gặp nhau đầu tiên, $n$ nhận giá trị nguyên dương nhỏ nhất là 1, tức là $k = C$. Như vậy, tận dụng đẳng thức này, sau khi hai con trỏ gặp nhau, ta có thể đưa một trong hai con trỏ về đầu danh sách và cho cả hai cùng đi từng bước một; vị trí gặp lại nhau chính là điểm bắt đầu của chu trình.

### Cài đặt

```cpp
--8<-- "docs/misc/code/two-pointer/two-pointer_1.cpp:core"
```

Độ phức tạp thời gian $O(n)$.
