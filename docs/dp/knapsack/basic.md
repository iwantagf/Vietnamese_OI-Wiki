author: Ir1d, sshwy, StudyingFather, Marcythm, partychicken, H-J-Granger, NachtgeistW, countercurrent-time, Enter-tainer, Tiphereth-A, weiranfu, greyqz, iamtwz, Konano, ksyx, ouuan, paigeman, wolfdan666, AngelKitty, CCXXXI, cjsoft, diauweb, Early0v0, ezoixx130, GekkaSaori, GoodCoder666, Henry-ZHR, HeRaNO, Link-cute, LovelyBuggies, LuoshuiTianyi, Makkiy, mgt, minghu6, odeinjul, oldoldtea, P-Y-Y, PotassiumWings, SamZhangQingChuan, shenshuaijie, Suyun514, weiyong1024, Xeonacid, xyf007, Alisahhh, Alphnia, c-forrest, cbw2007, dhbloo, fps5283, GavinZhengOI, Gesrua, hsfzLZH1, hydingsy, kenlig, kxccc, lychees, Menci, Peanut-Tang, PlanariaIce, sbofgayschool, shawlleyw, Siyuan, SukkaW, TianKong-y, tLLWtG, WAAutoMaton, x4Cx58x54, xk2013, zhb2000, zhufengning, hhc0001

Kiến thức tiên quyết: [Giới thiệu phần Quy hoạch động](../index.md).

## Giới thiệu

Trước khi đi sâu vào khái niệm "DP Knapsack", hãy cùng xem bài tập ví dụ sau đây:

???+ note "[「USACO07 DEC」Charm Bracelet](https://www.luogu.com.cn/problem/P2871)"
    Tóm tắt đề bài: Có $n$ vật phẩm và một chiếc túi có sức chứa $W$. Mỗi vật phẩm có hai thuộc tính là trọng lượng $w_{i}$ và giá trị $v_{i}$. Yêu cầu chọn một số vật phẩm bỏ vào túi sao cho tổng giá trị các vật phẩm trong túi là lớn nhất và tổng trọng lượng của chúng không vượt quá sức chứa của túi.

Trong ví dụ trên, vì mỗi vật phẩm chỉ có hai trạng thái khả dĩ (chọn hoặc không chọn), tương ứng với $0$ và $1$ trong hệ nhị phân, nên dạng bài toán này được gọi là "bài toán Knapsack 0-1".

## Knapsack 0-1 { #ba-lô-0-1 }

### Giải thích

Trong bài tập ví dụ, các dữ kiện đã biết gồm trọng lượng $w_{i}$, giá trị $v_{i}$ của vật phẩm thứ $i$, và tổng sức chứa $W$ của túi.

Đặt trạng thái DP $f_{i,j}$ là tổng giá trị lớn nhất có thể đạt được với chiếc túi có sức chứa $j$ khi chỉ được phép chọn trong $i$ vật phẩm đầu tiên.

Xét phép chuyển trạng thái. Giả sử hiện tại đã xử lý xong tất cả các trạng thái của $i-1$ vật phẩm đầu tiên. Khi đó, đối với vật phẩm thứ $i$: nếu không bỏ vào túi, sức chứa còn lại của túi không đổi và tổng giá trị vật phẩm trong túi cũng không đổi, nên giá trị lớn nhất trong trường hợp này là $f_{i-1,j}$; nếu bỏ vào túi, sức chứa còn lại sẽ giảm đi $w_{i}$ và tổng giá trị vật phẩm trong túi tăng thêm $v_{i}$, nên giá trị lớn nhất trong trường hợp này là $f_{i-1,j-w_{i}}+v_{i}$.

Từ đó suy ra công thức chuyển trạng thái:

$$
f_{i,j}=\max(f_{i-1,j},f_{i-1,j-w_{i}}+v_{i})
$$

Nếu dùng trực tiếp mảng hai chiều để lưu trạng thái sẽ bị lỗi vượt quá giới hạn bộ nhớ (MLE). Ta có thể tối ưu bằng cách dùng mảng cuốn (rolling array).

Do $f_i$ chỉ phụ thuộc vào $f_{i-1}$, ta có thể bỏ chiều thứ nhất, dùng trực tiếp $f_{i}$ để biểu thị giá trị lớn nhất khi sức chứa túi là $i$ tại thời điểm đang xét vật phẩm hiện tại, ta thu được công thức sau:

$$
f_j=\max \left(f_j,f_{j-w_i}+v_i\right)
$$

**Nhất định phải ghi nhớ và hiểu rõ công thức chuyển trạng thái này, bởi vì phần lớn công thức chuyển trạng thái của các bài toán Knapsack khác đều được suy ra từ đây.**

### Cài đặt

Lưu ý, đoạn code cốt lõi dưới đây tuy rất dễ nghĩ ra, nhưng lại **sai**:

=== "C++"
    ```cpp
    for (int i = 1; i <= n; i++)
      for (int l = 0; l <= W - w[i]; l++)
        f[l + w[i]] = max(f[l] + v[i], f[l + w[i]]);
    // Rút gọn từ f[i][l + w[i]] = max(max(f[i - 1][l + w[i]], f[i - 1][l] + v[i]),
    // f[i][l + w[i]]);
    ```

=== "Python"
    ```python
    for i in range(1, n + 1):
        for l in range(0, W - w[i] + 1):
            f[l + w[i]] = max(f[l] + v[i], f[l + w[i]])
    # Rút gọn từ f[i][l + w[i]] = max(max(f[i - 1][l + w[i]], f[i - 1][l] + v[i]),
    # f[i][l + w[i]])
    ```

Đoạn code này sai ở đâu? Sai ở thứ tự duyệt.

Quan sát đoạn code trên: đối với vật phẩm $i$ đang xử lý và trạng thái hiện tại $f_{i,j}$, khi $j\geqslant w_{i}$, $f_{i,j}$ sẽ bị ảnh hưởng bởi $f_{i,j-w_{i}}$. Điều này tương đương với việc có thể bỏ vật phẩm $i$ vào túi nhiều lần, không đúng với yêu cầu đề bài. (Thực tế, đây chính là lời giải cho bài toán Knapsack vô hạn)

Để tránh lỗi này, ta có thể đổi sang duyệt ngược từ $W$ về $w_{i}$, nhờ đó $f_{i,j}$ luôn được cập nhật trước $f_{i,j-w_{i}}$.

Do vậy, đoạn code cốt lõi thực tế là

=== "C++"
    ```cpp
    for (int i = 1; i <= n; i++)
      for (int l = W; l >= w[i]; l--) f[l] = max(f[l], f[l - w[i]] + v[i]);
    ```

=== "Python"
    ```python
    for i in range(1, n + 1):
        for l in range(W, w[i] - 1, -1):
            f[l] = max(f[l], f[l - w[i]] + v[i])
    ```

??? note "Code bài tập ví dụ"
    ```cpp
    --8<-- "docs/dp/code/knapsack/knapsack_1.cpp"
    ```

## Knapsack vô hạn { #ba-lô-vô-hạn }

### Giải thích

Mô hình Knapsack vô hạn tương tự với Knapsack 0-1, điểm khác biệt duy nhất là mỗi loại vật phẩm có thể được chọn vô số lần, thay vì chỉ được chọn tối đa một lần.

Áp dụng ý tưởng của Knapsack 0-1, định nghĩa trạng thái: đặt $f_{i,j}$ là giá trị lớn nhất có thể đạt được với chiếc túi có sức chứa $j$ khi chỉ được chọn trong $i$ loại vật phẩm đầu tiên.

Cần lưu ý rằng mặc dù định nghĩa giống với Knapsack 0-1, nhưng công thức chuyển trạng thái lại không giống với Knapsack 0-1.

### Quá trình

Có thể xét một cách làm naive: đối với vật phẩm thứ $i$, duyệt số lượng được chọn để chuyển trạng thái. Độ phức tạp thời gian của cách làm này là $O(nW^2)$, trong đó $n$ là tổng số loại vật phẩm và $W$ là sức chứa của túi.

Công thức chuyển trạng thái như sau:

$$
f_{i,j}=\max_{k=0}^{\lfloor j/w_i\rfloor}(f_{i-1,j-k\times w_i}+v_i\times k)
$$

Xét một cách tối ưu đơn giản: $f_{i,j}$ chỉ cần chuyển trạng thái từ $f_{i,j-w_i}$. Do đó công thức chuyển trạng thái là:

$$
f_{i,j}=\max(f_{i-1,j},f_{i,j-w_i}+v_i)
$$

Lý do là khi ta chuyển trạng thái như vậy, $f_{i,j-w_i}$ đã được cập nhật từ $f_{i,j-2\times w_i}$, nên $f_{i,j-w_i}$ chính là kết quả tối ưu thu được sau khi đã cân nhắc đầy đủ số lần chọn vật phẩm thứ $i$. Nói cách khác, thông qua tính chất cấu trúc con tối ưu cục bộ, ta đã tái sử dụng lại quá trình duyệt trước đó, qua đó tối ưu được độ phức tạp của việc duyệt.

Tương tự như Knapsack 0-1, ta có thể bỏ chiều thứ nhất để tối ưu độ phức tạp không gian. Nếu đã hiểu cách tối ưu của Knapsack 0-1, sẽ không khó để nhận ra vòng lặp sau khi nén chiều là vòng lặp xuôi (chính là cách tối ưu sai đã đề cập ở phần trên).

??? note "[「Luogu P1616」疯狂的采药 (Hái thuốc điên cuồng)](https://www.luogu.com.cn/problem/P1616)"
    Tóm tắt đề bài: Có $n$ loại vật phẩm và một chiếc túi có sức chứa $W$. Mỗi loại vật phẩm có hai thuộc tính là trọng lượng $w_{i}$ và giá trị $v_{i}$. Yêu cầu chọn một số vật phẩm bỏ vào túi sao cho tổng giá trị các vật phẩm trong túi là lớn nhất và tổng trọng lượng của chúng không vượt quá sức chứa của túi.

??? note "Code bài tập ví dụ"
    ```cpp
    --8<-- "docs/dp/code/knapsack/knapsack_2.cpp"
    ```

## Knapsack hữu hạn { #ba-lô-hữu-hạn }

Knapsack hữu hạn cũng là một biến thể của Knapsack 0-1. Điểm khác biệt với Knapsack 0-1 là mỗi loại vật phẩm có $k_i$ cái, chứ không phải chỉ có một cái.

Một ý tưởng ngây thơ là: chuyển đổi tương đương việc "chọn loại vật phẩm thứ $i$ tối đa $k_i$ lần" thành "có $k_i$ vật phẩm giống hệt nhau, mỗi vật phẩm chọn tối đa một lần". Như vậy bài toán được quy về mô hình Knapsack 0-1 và có thể giải bằng phương pháp ở trên. Công thức chuyển trạng thái như sau:

$$
f_{i,j}=\max_{k=0}^{k_i}(f_{i-1,j-k\times w_i}+v_i\times k)
$$

Độ phức tạp thời gian là $O(W\sum_{i=1}^nk_i)$.

??? note "Code cốt lõi"
    ```cpp
    for (int i = 1; i <= n; i++) {
      for (int weight = W; weight >= w[i]; weight--) {
        // Duyệt thêm một vòng lặp cho số lượng vật phẩm
        for (int k = 1; k * w[i] <= weight && k <= cnt[i]; k++) {
          dp[weight] = max(dp[weight], dp[weight - k * w[i]] + k * v[i]);
        }
      }
    }
    ```

### Tối ưu bằng phân nhóm nhị phân

Xét cách tối ưu. Ta vẫn nghĩ đến việc chuyển bài toán Knapsack hữu hạn thành mô hình Knapsack 0-1 để giải.

### Giải thích

Rõ ràng phần $O(nW)$ trong độ phức tạp không thể tối ưu thêm được nữa, ta chỉ có thể bắt đầu từ phần $O(\sum k_i)$. Để tiện trình bày, ta dùng $A_{i,j}$ để đại diện cho vật phẩm thứ $j$ được tách ra từ loại vật phẩm thứ $i$.

Trong cách làm naive, $\forall j\le k_i$, các $A_{i,j}$ đều biểu thị cùng một loại vật phẩm. Hiệu suất thấp chủ yếu là do tính toán lặp lại quá nhiều. Ví dụ, ta đã xét cả hai trường hợp hoàn toàn tương đương là "chọn đồng thời $A_{i,1},A_{i,2}$" và "chọn đồng thời $A_{i,2},A_{i,3}$". Kiểu tính toán lặp lại này xảy ra rất nhiều lần, do đó có thể bắt đầu từ việc tối ưu cách tách vật phẩm.

### Quá trình

"Phân nhóm nhị phân" có thể nâng cao hiệu suất tách.

Cụ thể, cho $A_{i,j}\left(j\in\left[0,\lfloor \log_2(k_i+1)\rfloor-1\right]\right)$ lần lượt biểu thị một vật phẩm lớn được "gộp" từ $2^{j}$ vật phẩm đơn lẻ. Đặc biệt, nếu $k_i+1$ không phải là lũy thừa nguyên của $2$, thì cần thêm vào cuối một vật phẩm lớn được "gộp" từ $k_i-2^{\lfloor \log_2(k_i+1)\rfloor}+1$ vật phẩm đơn lẻ để bù đủ.

Xét vài ví dụ:

-   $6=1+2+3$
-   $8=1+2+4+1$
-   $18=1+2+4+8+3$
-   $31=1+2+4+8+16$

Rõ ràng, thông qua cách tách trên, ta có thể biểu diễn bất kỳ cách chọn tương đương nào với $\le k_i$ vật phẩm. Sau khi tách từng loại vật phẩm theo cách trên, chỉ cần giải bằng phương pháp Knapsack 0-1 là được.

Độ phức tạp thời gian là $O(W\sum_{i=1}^n\log_2k_i)$.

### Cài đặt

??? note "Code phân nhóm nhị phân"
    === "C++"
        ```cpp
        index = 0;
        for (int i = 1; i <= m; i++) {
          int c = 1, p, h, k;
          cin >> p >> h >> k;
          while (k > c) {
            k -= c;
            list[++index].w = c * p;
            list[index].v = c * h;
            c *= 2;
          }
          list[++index].w = p * k;
          list[index].v = h * k;
        }
        ```
    
    === "Python"
        ```python
        index = 0
        for i in range(1, m + 1):
            c = 1
            p, h, k = map(int, input().split())
            while k > c:
                k -= c
                index += 1
                list[index].w = c * p
                list[index].v = c * h
                c *= 2
            index += 1
            list[index].w = p * k
            list[index].v = h * k
        ```

### Tối ưu bằng hàng đợi đơn điệu

Xem tại [Tối ưu bằng hàng đợi đơn điệu / ngăn xếp đơn điệu](../opt/monotonic-queue-stack.md).

Bài tập: [「Luogu P1776」宝物筛选\_NOI 导刊 2010 提高（02） (Lọc báu vật)](https://www.luogu.com.cn/problem/P1776)

## Đếm số cách chọn

Đối với bài toán cho trước sức chứa túi, chi phí vật phẩm và các ràng buộc khác, yêu cầu tính tổng số cách xếp vào túi sao cho đạt một sức chứa nhất định.

Dạng bài này chỉ cần đổi từ tìm giá trị lớn nhất sang tính tổng là được.

Ví dụ, công thức chuyển trạng thái của bài toán Knapsack 0-1 sẽ trở thành:

$$
\mathit{dp}_j \leftarrow \mathit{dp}_j + \mathit{dp}_{j-c_i} \qquad (j \ge c_i)
$$

Điều kiện cơ sở: $\mathit{dp}_0=1$

Bởi vì khi sức chứa bằng $0$ vẫn có một cách chọn, đó là không xếp gì cả.

## Tài liệu tham khảo và chú thích

-   [Chín bài giảng về bài toán Knapsack - Thôi Thiêm Dực](https://github.com/tianyicui/pack).
