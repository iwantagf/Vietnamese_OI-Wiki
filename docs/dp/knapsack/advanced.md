author: Ir1d, sshwy, StudyingFather, Marcythm, partychicken, H-J-Granger, NachtgeistW, countercurrent-time, Enter-tainer, Tiphereth-A, weiranfu, greyqz, iamtwz, Konano, ksyx, ouuan, paigeman, wolfdan666, AngelKitty, CCXXXI, cjsoft, diauweb, Early0v0, ezoixx130, GekkaSaori, GoodCoder666, Henry-ZHR, HeRaNO, Link-cute, LovelyBuggies, LuoshuiTianyi, Makkiy, mgt, minghu6, odeinjul, oldoldtea, P-Y-Y, PotassiumWings, SamZhangQingChuan, shenshuaijie, Suyun514, weiyong1024, Xeonacid, xyf007, Alisahhh, Alphnia, c-forrest, cbw2007, dhbloo, fps5283, GavinZhengOI, Gesrua, hsfzLZH1, hydingsy, kenlig, kxccc, lychees, Menci, Peanut-Tang, PlanariaIce, sbofgayschool, shawlleyw, Siyuan, SukkaW, TianKong-y, tLLWtG, WAAutoMaton, x4Cx58x54, xk2013, zhb2000, zhufengning, hhc0001

## Các kỹ thuật liên quan đến bài toán Knapsack { #các-kỹ-thuật-liên-quan-đến-bài-toán-ba-lô }

### Bài toán Knapsack với vật phẩm tổng quát hóa { #bài-toán-ba-lô-với-vật-phẩm-tổng-quát-hóa }

Trong dạng bài toán Knapsack này, mỗi vật phẩm đơn lẻ $i$ không có chi phí và giá trị cố định, mà giá trị của nó phụ thuộc vào lượng chi phí được phân bổ cho nó. Trong bài toán Knapsack có dung lượng $V$, khi chi phí phân bổ cho vật phẩm $i$ là $v_i$, giá trị thu được sẽ là $h_i\left(v_i\right)$.

Khi đó, ta duyệt trọng lượng $w'$ được phân bổ cho vật phẩm thứ $i$, giá trị của vật phẩm lúc này sẽ là $h_i(w')$, và tổng giá trị hiện tại là $f_{i - 1, w - w'} + h_i(w')$. Do đó, phương trình chuyển trạng thái lúc này là $f_{i, j} = \max \limits_{0 \le k \le j}(f_{i - 1, j - k} + h_i(k))$. Thực chất tất cả những điều trên chính là tích chập $(\max, +)$.

### Bài toán Knapsack phân nhóm { #bài-toán-ba-lô-phân-nhóm }

???+ note "[「Luogu P1757」Thông Thiên Chi Phân Tổ Bối Bao](https://www.luogu.com.cn/problem/P1757)"
    Có $n$ vật phẩm và một túi có kích thước $m$, vật phẩm thứ $i$ có giá trị $w_i$ và thể tích $v_i$. Đồng thời, mỗi vật phẩm thuộc về một nhóm, trong cùng một nhóm chỉ được chọn tối đa một vật phẩm. Hãy tìm tổng giá trị lớn nhất của các vật phẩm mà túi có thể chứa được.

Dạng bài này thực chất chỉ là chuyển từ «chọn một vật phẩm trong tất cả các vật phẩm» sang «chọn một vật phẩm trong nhóm hiện tại», vì vậy chỉ cần giải bài toán Knapsack 0-1 một lần cho mỗi nhóm là được.

Tiếp theo hãy xem cách lưu trữ. Dùng $t_{k,i}$ để biểu thị chỉ số của vật phẩm thứ $i$ trong nhóm thứ $k$, và dùng $\mathit{cnt}_k$ để biểu thị số lượng vật phẩm của nhóm thứ $k$.

#### Cài đặt

=== "C++"
    ```cpp
    --8<-- "docs/dp/code/knapsack/knapsack_4.cpp:core"
    ```

=== "Python"
    ```python
    for k in range(1, ts + 1):  # Duyệt qua từng nhóm
        for i in range(m, -1, -1):  # Duyệt dung lượng túi
            for j in range(1, cnt[k] + 1):  # Duyệt từng vật phẩm trong nhóm này
                if i >= w[t[k][j]]:  # Dung lượng túi đủ chứa
                    dp[i] = max(
                        dp[i], dp[i - w[t[k][j]]] + c[t[k][j]]
                    )  # Chuyển trạng thái giống như Knapsack 0-1
    ```

Cần lưu ý ở đây: **tuyệt đối không được nhầm thứ tự vòng lặp**, chỉ có như vậy mới đảm bảo tính đúng đắn.

### Bài toán Knapsack hoàn tác { #bài-toán-ba-lô-hoàn-tác }

Bài toán Knapsack 0-1 thông thường chỉ cần Quy hoạch động trực tiếp là có thể tính được số phương án, nhưng đôi khi sẽ gặp tình huống có dạng «tất cả các vật phẩm khác đều có thể chọn, chỉ có vài vật phẩm không thể chọn», và thường xuyên xuất hiện trường hợp trong cùng một nhóm vật phẩm có nhiều lần các vật phẩm khác nhau không được chọn, chẳng hạn như một số bài toán Knapsack trên cây phức tạp. Lúc này nếu Quy hoạch động trực tiếp có thể bị TLE, do đó cần dùng bài toán Knapsack hoàn tác để xử lý.

Nhận thấy rằng các vật phẩm trong túi không có thứ tự: đối với hai vật phẩm, việc đặt vật phẩm nào vào trước không gây ra bất kỳ ảnh hưởng nào đến trạng thái hiện tại, có thể coi **mỗi vật phẩm đều là vật phẩm được đặt vào sau cùng**. Vì vậy, ta có thể tính trước Quy hoạch động cho tất cả các vật phẩm, sau đó hoàn tác (hủy bỏ) đóng góp của một vật phẩm nào đó. Tức là:

$$
dp_j \gets dp_j - dp_{j - w_i}
$$

Lưu ý khi duyệt vòng lặp phải thực hiện từ nhỏ đến lớn, nếu không cách đóng góp của nó sẽ tương ứng với bài toán Knapsack vô hạn (Complete Knapsack).

## Các vấn đề khác về Knapsack { #các-vấn-đề-khác-về-ba-lô }

### Truy vết phương án

Truy vết phương án là việc ghi lại cách một trạng thái nào đó trong túi được suy ra. Dùng $g_{i,v}$ để biểu thị xem khi vật phẩm thứ $i$ chiếm không gian $v$ thì có chọn vật phẩm đó hay không, và ghi lại chiến lược đã chọn (chọn hoặc không chọn) trong quá trình chuyển trạng thái. Mã giả khi xuất kết quả:

```cpp
int v = V;  // Ghi lại không gian lưu trữ hiện tại

// Vì vật phẩm cuối cùng lưu trạng thái cuối cùng, nên duyệt từ vật phẩm cuối cùng
for (Duyệt từ vật phẩm cuối cùng về vật phẩm đầu tiên) {
  if (g[i][v]) {
    Đã chọn vật phẩm thứ i;
    v -= Trọng lượng của vật phẩm thứ i;
  } else {
    Không chọn vật phẩm thứ i;
  }
}
```

### Đếm tổng số phương án tối ưu

Để đếm tổng số phương án tối ưu, ta cần sửa đổi đôi chút định nghĩa mảng $\mathit{dp}$ trong bài toán Knapsack 0-1: trạng thái DP $f_{i,j}$ là tổng giá trị lớn nhất có thể đạt được khi chỉ được đặt $i$ vật phẩm đầu tiên vào túi có dung lượng $j$ sao cho «xếp vừa khít đầy».

Sau khi sửa đổi như vậy, mỗi trạng thái DP đều có thể dùng thêm một mảng $g_{i,j}$ để biểu thị số lượng phương án.

$f_{i,j}$ biểu thị giá trị lớn nhất khi chỉ xét $i$ vật phẩm đầu tiên và thể tích túi «vừa khít» là $j$.

$g_{i,j}$ biểu thị số phương án tối ưu khi chỉ xét $i$ vật phẩm đầu tiên và thể tích túi «vừa khít» là $j$.

Phương trình chuyển trạng thái:

Nếu $f_{i,j} = f_{i-1,j}$ và $f_{i,j} \neq f_{i-1,j-v}+w$ chứng tỏ lúc này không chọn đặt vật phẩm vào túi sẽ tối ưu hơn, số phương án được chuyển từ $g_{i-1,j}$,

Nếu $f_{i,j} \neq f_{i-1,j}$ và $f_{i,j} = f_{i-1,j-v}+w$ chứng tỏ lúc này chọn đặt vật phẩm vào túi sẽ tối ưu hơn, số phương án được chuyển từ $g_{i-1,j-v}$,

Nếu $f_{i,j} = f_{i-1,j}$ và $f_{i,j} = f_{i-1,j-v}+w$ chứng tỏ đặt vào hay không đặt vào đều có thể đạt được lời giải tối ưu, số phương án được chuyển từ $g_{i-1,j}$ và $g_{i-1,j-v}$.

Điều kiện khởi tạo:

```cpp
memset(f, 0xcf, sizeof(f));
// Vì tìm giá trị lớn nhất, khởi tạo là âm vô cùng để tránh chuyển trạng thái khi chưa xếp đầy
// Nếu tìm giá trị nhỏ nhất, khởi tạo là dương vô cùng 0x3f
f[0] = 0;
g[0] = 1;  // Không xếp gì cả là một phương án
```

Vì thể tích lớn nhất của túi có khả năng không thể xếp đầy, nên lời giải tối ưu không nhất thiết phải là $f_{m}$.

Cuối cùng, thông qua việc tìm giá trị của lời giải tối ưu, ta cộng tất cả số phương án trong mảng $g_{j}$ mà tại đó đạt được giá trị tối ưu là được.

???+ note "Cài đặt"
    ```cpp
    for (int i = 0; i < N; i++) {
      for (int j = V; j >= v[i]; j--) {
        int tmp = std::max(dp[j], dp[j - v[i]] + w[i]);
        int c = 0;
        if (tmp == dp[j]) c += cnt[j];                       // Nếu chuyển trạng thái từ dp[j]
        if (tmp == dp[j - v[i]] + w[i]) c += cnt[j - v[i]];  // Nếu chuyển trạng thái từ dp[j-v[i]]
        dp[j] = tmp;
        cnt[j] = c;
      }
    }
    int max = 0;  // Tìm lời giải tối ưu
    for (int i = 0; i <= V; i++) {
      max = std::max(max, dp[i]);
    }
    int res = 0;
    for (int i = 0; i <= V; i++) {
      if (dp[i] == max) {
        res += cnt[i];  // Tính tổng số phương án đạt lời giải tối ưu
      }
    }
    ```

### Lời giải tối ưu thứ k của bài toán Knapsack { #lời-giải-tối-ưu-thứ-k-của-bài-toán-ba-lô }

Bài toán Knapsack 0-1 thông thường yêu cầu tìm lời giải tối ưu nhất, nếu chỉnh sửa đôi chút phương pháp DP Knapsack thông thường bằng cách thêm một chiều để ghi lại $k$ lời giải tối ưu đầu tiên ở trạng thái hiện tại, ta sẽ thu được thuật toán tìm lời giải tối ưu thứ $k$ của bài toán Knapsack 0-1.
Cụ thể: $f_{i,j,k}$ ghi lại tổng giá trị lớn thứ $k$ có thể đạt được khi chọn các vật phẩm trong $i$ vật phẩm đầu tiên có tổng thể tích là $j$. Trạng thái này có thể hiểu là mở rộng từ $f_{i,j}$ (chỉ cần lưu một giá trị trong Knapsack 0-1 thông thường) thành lưu một dãy các lời giải tối ưu đã được sắp xếp. Khi chuyển trạng thái, cách tính lời giải tối ưu của Knapsack thông thường là $f_{i,j}=\max(f_{i-1,j},f_{i-1,j-v_i}+w_i)$, bây giờ ta cần gộp hai dãy giảm dần có kích thước $k$ là $f_{i-1,j}$ và $f_{i-1,j-v_i}+w_i$, rồi giữ lại $k$ giá trị lớn nhất sau khi gộp để lưu vào $f_{i,j}$. Bước này sử dụng phương pháp hai con trỏ (Two Pointers), độ phức tạp là $O(k)$, tổng độ phức tạp thời gian là $O(nmk)$. Về mặt không gian, phương pháp này giống như Knapsack thông thường, có thể nén bỏ chiều đầu tiên, độ phức tạp là $O(mk)$.

??? note "Bài tập ví dụ [HDU 2639 Bone Collector II](https://acm.hdu.edu.cn/showproblem.php?pid=2639)"
    Tìm lời giải tối ưu thứ $k$ nghiêm ngặt của bài toán Knapsack 0-1. $n \leq 100,v \leq 1000,k \leq 30$

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/dp/code/knapsack/knapsack_3.cpp:core"
    ```

## Các bài toán liên quan đến Knapsack { #các-bài-toán-liên-quan-đến-ba-lô }

### Bài toán Knapsack hỗn hợp { #bài-toán-ba-lô-hỗn-hợp }

Bài toán Knapsack hỗn hợp là sự kết hợp giữa Knapsack 0-1, Knapsack vô hạn và Knapsack hữu hạn: có vật phẩm chỉ được lấy một lần, có vật phẩm được lấy vô hạn lần, và có vật phẩm chỉ được lấy $k$ lần.

Dạng bài này thoạt nhìn có vẻ khó, nhưng việc lựa chọn mỗi vật phẩm vẫn độc lập với nhau, do đó chỉ cần xác định vật phẩm hiện tại thuộc loại Knapsack nào rồi dùng phương pháp tương ứng để xử lý là được.

#### Bài tập ví dụ

???+ note "[「Luogu P1833」Anh Đào](https://www.luogu.com.cn/problem/P1833)"
    Có $n$ loại cây hoa anh đào và khoảng thời gian dài $T$, có loại cây anh đào chỉ có thể ngắm một lần, có loại chỉ có thể ngắm tối đa $A_{i}$ lần, có loại có thể ngắm vô số lần. Mỗi cây hoa anh đào đều có một giá trị thẩm mỹ $C_{i}$, hỏi trong khoảng thời gian $T$ nên ngắm những cây hoa anh đào nào để tổng giá trị thẩm mỹ là cao nhất.

??? note "Code trọng tâm"
    ```cpp
    --8<-- "docs/dp/code/knapsack/knapsack_5.cpp:core"
    ```

Bài tập luyện tập: [HDU 5410 CRB and His Birthday](https://acm.hdu.edu.cn/showproblem.php?pid=5410)

### Bài toán Knapsack hai chiều chi phí { #bài-toán-ba-lô-hai-chiều-chi-phí }

???+ note "[「Luogu P1855」Vắt Kiệt kkksc03](https://www.luogu.com.cn/problem/P1855)"
    Có $n$ nhiệm vụ cần hoàn thành, hoàn thành nhiệm vụ thứ $i$ cần tiêu tốn $t_i$ phút và phát sinh chi phí $c_i$ đồng.
    
    Hiện có $T$ phút thời gian và $W$ đồng tiền để xử lý các nhiệm vụ này, hỏi có thể hoàn thành tối đa bao nhiêu nhiệm vụ.

Bài này rất rõ ràng là bài toán Knapsack 0-1, nhưng điểm khác biệt là việc chọn một vật phẩm sẽ tiêu tốn hai loại chi phí (kinh phí, thời gian), chỉ cần thêm một chiều vào trạng thái để lưu loại chi phí thứ hai là được. Lúc này phương trình chuyển trạng thái trở thành $f_{i, j, k} = \max(f_{i - 1, j, k}, f_{i - 1, j - t_i, k - c_i} + w_i)$. Trong bài này, các $w_i$ đều bằng $1$.

Lúc này cần chú ý, việc mở thêm một chiều để lưu chỉ số vật phẩm là không phù hợp, vì rất dễ bị MLE.

#### Cài đặt

=== "C++"
    ```cpp
    --8<-- "docs/dp/code/knapsack/knapsack_6.cpp:core"
    ```

=== "Python"
    ```python
    for k in range(1, n + 1):
        for i in range(m, mi - 1, -1):  # Duyệt một vòng theo kinh phí
            for j in range(t, ti - 1, -1):  # Duyệt một vòng theo thời gian
                dp[i][j] = max(dp[i][j], dp[i - mi][j - ti] + 1)
    ```

### Bài toán Knapsack có phụ thuộc { #bài-toán-ba-lô-có-phụ-thuộc }

???+ note "[「Luogu P1064」Phương Án Dự Toán Của Kim Minh](https://www.luogu.com.cn/problem/P1064)"
    Kim Minh có $n$ đồng tiền, muốn mua $m$ vật phẩm, vật phẩm thứ $i$ có giá là $v_i$, độ quan trọng là $p_i$. Một số vật phẩm là phụ kiện đi kèm của một vật phẩm chính nào đó; muốn mua vật phẩm này thì bắt buộc phải mua vật phẩm chính của nó.
    
    Mục tiêu là làm cho tổng của $v_i \times p_i$ của tất cả các vật phẩm đã mua đạt giá trị lớn nhất.

Chỉ cần coi trực tiếp như [Bài toán Knapsack trên cây](../tree.md#balo-trên-cây) để xử lý là được. Lưu ý ở bước cuối cùng phải gộp tất cả các túi lại với nhau.

## Tài liệu tham khảo và chú thích

-   [Chín bài giảng về bài toán Knapsack - Thôi Thiêm Dực](https://github.com/tianyicui/pack).
