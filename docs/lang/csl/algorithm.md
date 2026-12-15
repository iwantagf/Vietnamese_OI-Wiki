STL cung cấp khoảng 100 hàm mẫu (template) cài đặt thuật toán, chủ yếu nằm trong `<algorithm>`, và một phần nằm trong `<numeric>` và `<functional>`. Để xem danh sách đầy đủ các hàm, vui lòng [tham khảo tài liệu tham chiếu](https://zh.cppreference.com/w/cpp/algorithm); các nội dung liên quan đến sắp xếp có thể tham khảo tại [trang tương ứng về sắp xếp](../../basic/stl-sort.md).

-   `find`: Tìm kiếm tuần tự. `find(v.begin(), v.end(), value)`, trong đó `value` là giá trị cần tìm.

-   `reverse`: Đảo ngược mảng, string. `reverse(v.begin(), v.end())` hoặc `reverse(a + begin, a + end)`.

-   `unique`: Loại bỏ các phần tử trùng lặp liền kề trong container. `unique(ForwardIterator first, ForwardIterator last)`, giá trị trả về là iterator trỏ đến vị trí kết thúc của container **sau khi khử trùng lặp**, kích thước của container gốc không thay đổi. Kết hợp sử dụng với `sort` có thể khử trùng lặp hoàn toàn cho cả container.

-   `random_shuffle`: Xáo trộn ngẫu nhiên mảng. `random_shuffle(v.begin(), v.end())` hoặc `random_shuffle(v + begin, v + end)`.

    ???+ warning "Hàm `random_shuffle` đã bị loại bỏ trong các chuẩn C++ mới nhất"
        `random_shuffle` bị đánh dấu lỗi thời (deprecated) từ C++14 và bị loại bỏ từ C++17.
        
        Trong C++11 và các chuẩn mới hơn, bạn có thể sử dụng hàm `shuffle` thay thế cho `random_shuffle` trước đây. Cách sử dụng là `shuffle(v.begin(), v.end(), rng)` (tham số cuối cùng là bộ sinh số ngẫu nhiên, thường dùng bộ sinh số giả ngẫu nhiên Mersenne Twister [`mt19937`](https://zh.cppreference.com/w/cpp/numeric/random/mersenne_twister_engine) được gieo hạt bằng bộ sinh số ngẫu nhiên thực [`random_device`](https://zh.cppreference.com/w/cpp/numeric/random/random_device)).
        
        ```cpp
        // #include <random>
        std::mt19937 rng(std::random_device{}());
        std::shuffle(v.begin(), v.end(), rng);
        ```

-   `sort`: Sắp xếp. `sort(v.begin(), v.end(), cmp)` hoặc `sort(a + begin, a + end, cmp)`, trong đó `end` là vị trí ngay sau phần tử cuối cùng của mảng cần sắp xếp, `cmp` là hàm so sánh tự định nghĩa.

-   `stable_sort`: Sắp xếp ổn định, cách dùng giống `sort()`.

-   `nth_element`: Phân loại theo phạm vi chỉ định, tức là tìm phần tử lớn thứ $n$ trong dãy sao cho bên trái nó đều là các số nhỏ hơn nó, và bên phải đều là các số lớn hơn nó. `nth_element(v.begin(), v.begin() + n, v.end(), cmp)` hoặc `nth_element(a + begin, a + begin + n, a + end, cmp)`.

-   `binary_search`: Tìm kiếm nhị phân. `binary_search(v.begin(), v.end(), value)`, trong đó `value` là giá trị cần tìm.

-   `merge`: **Trộn có thứ tự** hai dãy (đã được sắp xếp) vào **insert iterator** của dãy thứ ba. `merge(v1.begin(), v1.end(), v2.begin(), v2.end() ,back_inserter(v3))`.

-   `inplace_merge`: **Trộn tại chỗ thành một dãy có thứ tự** hai đoạn `[first,middle), [middle,last)` (đã được sắp xếp theo toán tử nhỏ hơn). `inplace_merge(v.begin(), v.begin() + middle, v.end())`.

-   `lower_bound`: Tìm kiếm nhị phân trong dãy có thứ tự, trả về iterator trỏ đến vị trí của phần tử đầu tiên **lớn hơn hoặc bằng** $x$. Nếu không tồn tại phần tử như vậy, trả về iterator cuối. `lower_bound(v.begin(),v.end(),x)`.

-   `upper_bound`: Tìm kiếm nhị phân trong dãy có thứ tự, trả về iterator trỏ đến vị trí của phần tử đầu tiên **lớn hơn** $x$. Nếu không tồn tại phần tử như vậy, trả về iterator cuối. `upper_bound(v.begin(),v.end(),x)`.

    ???+ warning "Độ phức tạp thời gian của `lower_bound` và `upper_bound`"
        Trong mảng thông thường, độ phức tạp thời gian của cả hai hàm này đều là $O(\log n)$, nhưng trong các container kết hợp như `set`, việc gọi trực tiếp `lower_bound(s.begin(),s.end(),val)` có độ phức tạp thời gian là $O(n)$.
        
        Các container kết hợp như `set` đã đóng gói sẵn các hàm như `lower_bound` (như `s.lower_bound(val)`), khi gọi theo cách này thì độ phức tạp thời gian là $O(\log n)$.

-   `next_permutation`: Biến đổi hoán vị hiện tại thành **hoán vị tiếp theo trong toàn bộ các hoán vị**. Nếu hoán vị hiện tại đã là **hoán vị cuối cùng** (các phần tử được sắp xếp hoàn toàn từ lớn đến nhỏ), hàm trả về `false` và biến đổi hoán vị thành **hoán vị đầu tiên** (các phần tử được sắp xếp hoàn toàn từ nhỏ đến lớn); ngược lại, hàm trả về `true`. `next_permutation(v.begin(), v.end())` hoặc `next_permutation(v + begin, v + end)`.

-   `prev_permutation`: Biến đổi hoán vị hiện tại thành **hoán vị liền trước trong toàn bộ các hoán vị**. Cách dùng giống `next_permutation`.

-   `partial_sum`: Tính mảng cộng dồn (Prefix Sum). Giả sử container nguồn là $x$, container đích là $y$, khi đó gán $y[i]=x[0]+x[1]+\dots+x[i]$. `partial_sum(src.begin(), src.end(), back_inserter(dst))`.

### Ví dụ sử dụng

-   Sử dụng `next_permutation` để sinh toàn bộ hoán vị từ $1$ đến $9$. Bài tập ví dụ: [Luogu P1706 全排列问题](https://www.luogu.com.cn/problem/P1706)

    ???+ note "Cài đặt"
        ```cpp
        int N = 9, a[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        do {
          for (int i = 0; i < N; i++) cout << a[i] << " ";
          cout << endl;
        } while (next_permutation(a, a + N));
        ```
-   Sử dụng `lower_bound` và `upper_bound` để tìm ranh giới giữa các phần tử nhỏ hơn $x$, bằng $x$, và lớn hơn $x$ trong mảng có thứ tự $a$.

    ???+ note "Cài đặt"
        ```cpp
        int N = 10, a[] = {1, 1, 2, 4, 5, 5, 7, 7, 9, 9}, x = 5;
        int i = lower_bound(a, a + N, x) - a, j = upper_bound(a, a + N, x) - a;
        // a[0] ~ a[i - 1] là các phần tử nhỏ hơn x, a[i] ~ a[j - 1] là các phần tử bằng
        // x, a[j] ~ a[N - 1] là các phần tử lớn hơn x
        cout << i << " " << j << endl;
        ```
-   Sử dụng `partial_sum` để tính mảng cộng dồn (Prefix Sum) của các phần tử trong $src$ và lưu vào $dst$.

    ???+ note "Cài đặt"
        ```cpp
        vector<int> src = {1, 2, 3, 4, 5}, dst;
        // Tính mảng cộng dồn của các phần tử trong src, dst[i] = src[0] + ... + src[i]
        // Hàm back_inserter tác động lên container dst, cung cấp một iterator
        partial_sum(src.begin(), src.end(), back_inserter(dst));
        for (unsigned int i = 0; i < dst.size(); i++) cout << dst[i] << " ";
        ```
-   Sử dụng `lower_bound` để tìm phần tử gần $x$ nhất trong mảng có thứ tự $a$. Bài tập ví dụ: [UVa10487 Closest Sums](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=16&page=show_problem&problem=1428)

    ???+ note "Cài đặt"
        ```cpp
        int N = 10, a[] = {1, 1, 2, 4, 5, 5, 8, 8, 9, 9}, x = 6;
        // lower_bound sẽ trả về địa chỉ của phần tử đầu tiên lớn hơn hoặc bằng x trong
        // a, i tính ra là chỉ số của nó
        int i = lower_bound(a, a + N, x) - a;
        // Trong hai trường hợp sau, a[i] (phần tử đầu tiên >= x trong a) chính là đáp
        // án:
        // 1. Phần tử nhỏ nhất trong a cũng lớn hơn hoặc bằng x;
        // 2. Trong a tồn tại phần tử >= x, và phần tử đầu tiên >= x (a[i])
        // gần x hơn so với phần tử cuối cùng < x (a[i - 1]);
        // Ngược lại, a[i - 1] (phần tử cuối cùng < x trong a) chính là đáp án
        if (i == 0 || (i < N && a[i] - x < x - a[i - 1]))
          cout << a[i];
        else
          cout << a[i - 1];
        ```
-   Sử dụng `sort` và `unique` để tìm **giá trị nhỏ thứ $k$** trong mảng $a$ (chú ý: các giá trị xuất hiện lặp lại chỉ tính một lần, do đó bài toán này không phải tìm phần tử nhỏ thứ $k$). Bài tập ví dụ: [Luogu P1138 第 k 小整数](https://www.luogu.com.cn/problem/P1138)

    ???+ note "Cài đặt"
        ```cpp
        int N = 10, a[] = {1, 3, 3, 7, 2, 5, 1, 2, 4, 6}, k = 3;
        sort(a, a + N);
        // unique sẽ trả về địa chỉ ngay sau phần tử cuối cùng của mảng sau khi khử
        // trùng lặp, cnt tính ra là độ dài mảng sau khi khử trùng lặp
        int cnt = unique(a, a + N) - a;
        cout << a[k - 1];
        ```
