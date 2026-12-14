Trang này sẽ giới thiệu ngắn gọn về thuật toán tham lam.

## Giới thiệu

Thuật toán tham lam (greedy algorithm) dùng máy tính để mô phỏng quá trình ra quyết định của một người "tham lam". Người này vô cùng tham lam, ở mỗi bước hành động luôn chọn thao tác tối ưu theo một tiêu chí nào đó. Hơn nữa, tầm nhìn của họ ngắn hạn, luôn chỉ nhìn vào trước mắt mà không cân nhắc những ảnh hưởng có thể gây ra về sau.

Phương pháp tham lam không phải lúc nào cũng thu được lời giải tối ưu, vì vậy khi sử dụng phương pháp tham lam, thông thường cần đảm bảo rằng bản thân có thể chứng minh tính đúng đắn của nó.

## Giải thích

### Phạm vi áp dụng

Thuật toán tham lam đặc biệt hiệu quả trong các bài toán có cấu trúc con tối ưu (optimal substructure). Cấu trúc con tối ưu có nghĩa là bài toán có thể phân rã thành các bài toán con để giải quyết, và lời giải tối ưu của các bài toán con có thể suy ra lời giải tối ưu của bài toán cuối cùng.[^ref1]

### Chứng minh

Các hướng chứng minh thường gặp bao gồm phương pháp lập luận trao đổi (exchange argument) và quy nạp toán học, cả hai cũng có thể kết hợp với nhau.

1.  Lập luận trao đổi: Xuất phát từ một lời giải tối ưu bất kỳ, thông qua hữu hạn lần trao đổi hoặc thay thế mà vẫn giữ nguyên tính hợp lệ và không làm giá trị mục tiêu xấu đi, biến đổi nó thành lời giải thu được từ thuật toán tham lam, từ đó chứng minh lời giải tham lam cũng là lời giải tối ưu. Thường viết chứng minh bằng phương pháp phản chứng.
2.  Quy nạp: Trước tiên tính lời giải tối ưu $F_1$ cho trường hợp biên (ví dụ $n = 1$), sau đó chứng minh rằng: với mọi $n$, $F_{n+1}$ đều có thể suy ra kết quả từ $F_{n}$.

## Điểm trọng tâm

### Các dạng bài thường gặp

Trong các bài tập ở mức độ dưới bảng nâng cao (NOIP), có hai dạng tham lam phổ biến nhất.

-   Sắp xếp XXX theo một thứ tự nào đó, sau đó chọn theo một thứ tự nhất định (ví dụ từ nhỏ đến lớn).
-   Mỗi lần lấy phần tử lớn nhất/nhỏ nhất trong XXX và cập nhật XXX. (Đôi khi thao tác lấy giá trị lớn nhất/nhỏ nhất có thể tối ưu hóa, chẳng hạn duy trì bằng hàng đợi ưu tiên)

Sự khác biệt giữa hai dạng là dạng trước chắc chắn là ngoại tuyến (offline), có thể xử lý trước rồi mới chọn; dạng sau có thể là trực tuyến (online), cần vừa xử lý vừa chọn.

### Cách giải bằng sắp xếp

Trường hợp thường gặp của phương pháp sắp xếp / trao đổi hai phần tử kề nhau là đầu vào là một mảng chứa vài trọng số (thường từ một đến hai), thông qua sắp xếp rồi duyệt mô phỏng tính toán để tìm ra giá trị tối ưu.

???+ note "Bài tập ví dụ [NOIP 2012 Trò chơi Quốc vương](https://www.luogu.com.cn/problem/P1080)"
    Nhân dịp quốc khánh nước H, quốc vương mời $n$ vị đại thần đến chơi một trò chơi có thưởng. Trước tiên, ngài bảo mỗi đại thần viết một số nguyên lên tay trái và tay phải, bản thân quốc vương cũng viết một số nguyên lên tay trái và tay phải. Sau đó, cho $n$ vị đại thần này xếp thành một hàng, quốc vương đứng ở đầu hàng. Sau khi xếp hàng xong, tất cả các đại thần sẽ nhận được một số đồng vàng do quốc vương ban thưởng; số đồng vàng mà mỗi đại thần nhận được là: tích các số trên tay trái của tất cả những người đứng trước đại thần đó chia cho số trên tay phải của chính đại thần đó, rồi lấy phần nguyên dưới (làm tròn xuống).
    
    Quốc vương không muốn một đại thần nào đó nhận được quá nhiều phần thưởng, vì vậy ngài muốn nhờ bạn sắp xếp lại thứ tự của hàng sao cho đại thần nhận được nhiều phần thưởng nhất có số phần thưởng ít nhất có thể. Lưu ý, vị trí của quốc vương luôn ở đầu hàng.

??? note "Ý tưởng giải"
    Giả sử trong hoán vị hiện tại, các số trên tay trái và tay phải của đại thần thứ $i$ lần lượt là $a_i, b_i$. Xét việc suy ra chiến lược tham lam bằng phương pháp trao đổi hai phần tử kề nhau.
    
    Tạm thời bỏ qua việc làm tròn xuống, dùng $s$ biểu thị tích các $a_i$ của tất cả những người đứng trước đại thần thứ $i$. Phần thưởng lớn nhất trong hai người trước khi trao đổi là
    
    $$
    \dfrac{s}{b_i b_{i+1}}\max(b_{i+1},a_i b_i),\tag{1}
    $$
    
    Phần thưởng lớn nhất trong hai người sau khi trao đổi là
    
    $$
    \dfrac{s}{b_i b_{i+1}}\max(b_i,a_{i+1}b_{i+1}).\tag{2}
    $$
    
    Nếu $a_i b_i\le a_{i+1}b_{i+1}$, do $b_{i+1}\le a_{i+1}b_{i+1}$, nên biểu thức $(1)$ không lớn hơn biểu thức $(2)$. Phép làm tròn xuống là đơn điệu, và $\max(\lfloor u\rfloor,\lfloor v\rfloor)=\lfloor\max(u,v)\rfloor$, nên sau khi đổi chỗ hai người, phần thưởng lớn nhất sẽ không nhỏ đi. Do đó, sắp xếp tăng dần theo $a_i b_i$ chính là lời giải tối ưu.
    
    Khi cài đặt, chúng ta dùng một struct để lưu hai số đầu vào và nạp chồng toán tử:
    
    ```cpp
    struct uv {
      int a, b;
    
      bool operator<(const uv& x) const { return 1LL * a * b < 1LL * x.a * x.b; }
    };
    ```

### Cách giải tham lam hối hận (Regret Greedy)

Ý tưởng là tạm thời chấp nhận lựa chọn mới; nếu xảy ra xung đột ràng buộc, thì trong tập đã chọn sẽ hủy bỏ lựa chọn kém nhất theo tiêu chí tham lam. Chiến lược vẫn cần chứng minh tính đúng đắn.

???+ note "Bài tập ví dụ [「USACO09OPEN」Lập lịch công việc Work Scheduling](https://www.luogu.com.cn/problem/P2949)"
    Ngày làm việc của John bắt đầu từ thời điểm $0$, có $10^9$ đơn vị thời gian. Tại bất kỳ đơn vị thời gian nào, anh ấy đều có thể chọn hoàn thành bất kỳ công việc nào trong $N(1 \leq N \leq 10^5)$ công việc được đánh số từ $1$ đến $N$. Thời hạn hoàn thành của công việc $i$ là $D_i(1 \leq D_i \leq 10^9)$, lợi nhuận thu được sau khi hoàn thành là $P_i( 1\leq P_i\leq 10^9 )$. Với lợi nhuận và thời hạn công việc đã cho, hãy tìm lợi nhuận tối đa mà John có thể thu được.

??? note "Ý tưởng giải"
    1.  Trước tiên giả sử làm tất cả các công việc, sắp xếp các công việc theo thời hạn hoàn thành rồi đưa vào hàng đợi;
    2.  Khi xét công việc thứ `i` nên làm hay không làm, nếu thời hạn hoàn thành của nó thỏa mãn điều kiện, thì so sánh nó với phần tử có thù lao nhỏ nhất trong hàng đợi; nếu công việc thứ `i` có thù lao cao hơn (hối hận), thì `ans += a[i].p - q.top()`.  
        Dùng hàng đợi ưu tiên (min-heap) để duy trì phần tử đầu hàng đợi là nhỏ nhất.
    3.  Khi `a[i].d<=q.size()` có thể hiểu như sau: trong khoảng thời gian từ 0 đến `a[i].d` chỉ có thể làm được `a[i].d` nhiệm vụ, mà nếu `q.size()>=a[i].d` chứng tỏ thời gian để hoàn thành `q.size()` nhiệm vụ lớn hơn hoặc bằng thời gian `a[i].d`, vì vậy khi nhiệm vụ thứ `i` có lợi nhuận lớn hơn thì nên đổi nhiệm vụ nhỏ nhất ra khỏi hàng đợi ưu tiên.

??? note "Mã nguồn tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/basic/code/greedy/greedy_1.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/basic/code/greedy/greedy_1.py"
        ```

??? note "Phân tích độ phức tạp"
    -   Độ phức tạp không gian: Khi đầu vào có $n$ nhiệm vụ, sử dụng $n$ phần tử của mảng $a$, trong trường hợp xấu nhất hàng đợi ưu tiên sẽ lưu trữ $n$ phần tử, nên độ phức tạp không gian là $O(n)$.
    -   Độ phức tạp thời gian: Độ phức tạp thời gian của `std::sort` là $O(n\log n)$, độ phức tạp thời gian để duy trì hàng đợi ưu tiên là $O(n\log n)$, tóm lại độ phức tạp thời gian là $O(n\log n)$.

## Sự khác biệt với Quy hoạch động (DP)

Tham lam thông thường dựa vào các lựa chọn cục bộ có thể chứng minh là an toàn; còn Quy hoạch động (DP) thì duy trì giá trị tối ưu của từng trạng thái và so sánh các phép chuyển trạng thái ứng cử viên.

## Bài tập

-   [「USACO1.3」Barn Repair](https://www.luogu.com.cn/problem/P1209)
-   [Luogu P2123 Trò chơi Hoàng hậu](https://www.luogu.com.cn/problem/P2123)
-   [Các bài tập gắn thẻ thuật toán tham lam trên LeetCode](https://leetcode-cn.com/tag/greedy/)

## Tài liệu tham khảo và chú thích

[^ref1]: [Thuật toán tham lam - Wikipedia tiếng Trung](https://zh.wikipedia.org/wiki/%E8%B4%AA%E5%BF%83%E7%AE%97%E6%B3%95)
