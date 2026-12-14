author: GoodCoder666, Ir1d, Marcythm, ouuan, hsfzLZH1, Xeonacid, greyqz, Chrogeek, ftxj, sshwy, LuoshuiTianyi, hyp1231, sun2snow, Desmos666-xh

## Giới thiệu

Heavy-Light Decomposition (HLD) được sử dụng để phân rã một cây thành một số chuỗi (chain), nhằm duy trì thông tin trên các đường đi của cây.

Cụ thể, toàn bộ cây được chia thành nhiều chuỗi để ghép thành cấu trúc tuyến tính, sau đó sử dụng các cấu trúc dữ liệu khác để duy trì thông tin.

**Heavy-Light Decomposition** (phân rã cây thành chuỗi) có nhiều dạng, như **Heavy-Light Decomposition (phân rã chuỗi nặng)**, **Long-Chain Decomposition (phân rã chuỗi dài)** và phép phân rã dùng cho Link/Cut Tree (đôi khi được gọi là "phân rã chuỗi thực" - Real-Chain Decomposition). Trong hầu hết các trường hợp (khi không có chú thích đặc biệt), thuật ngữ "HLD" hay "phân rã cây thành chuỗi" đều chỉ **Heavy-Light Decomposition (phân rã chuỗi nặng)**.

Heavy-Light Decomposition có thể chia bất kỳ đường đi nào trên cây thành không quá $O(\log n)$ chuỗi liên tiếp; các đỉnh trên mỗi chuỗi có độ sâu khác nhau (tức là một chuỗi đi từ dưới lên trên, trong đó LCA của tất cả các đỉnh trên chuỗi chính là một đầu mút của chuỗi).

Heavy-Light Decomposition cũng đảm bảo thứ tự DFS của các đỉnh trên mỗi chuỗi được chia là liên tiếp, do đó có thể dễ dàng sử dụng các cấu trúc dữ liệu duy trì dãy (như Cây phân đoạn - Segment Tree) để duy trì thông tin trên đường đi của cây. Ví dụ:

1.  Cập nhật giá trị của tất cả các đỉnh **trên đường đi giữa hai đỉnh bất kỳ trên cây**.
2.  Truy vấn **tổng / cực trị / các thông tin khác (có thể duy trì bằng cấu trúc dữ liệu trên dãy và dễ dàng gộp lại)** của trọng số các đỉnh **trên đường đi giữa hai đỉnh bất kỳ trên cây**.

Ngoài việc kết hợp với các cấu trúc dữ liệu để duy trì thông tin đường đi trên cây, HLD còn có thể dùng để tìm LCA trong $O(\log n)$ (với hằng số nhỏ). Trong một số bài toán, ta còn có thể tận dụng các tính chất của HLD để áp dụng một cách linh hoạt.

## Heavy-Light Decomposition (Phân rã chuỗi nặng)

Ta đưa ra một số định nghĩa:

Định nghĩa **nút con nặng (heavy child)** là nút con có kích thước cây con lớn nhất trong số các nút con của nút hiện tại. Nếu có nhiều nút con có cây con lớn nhất, chọn bất kỳ một nút. Nếu không có nút con nào, nút đó không có nút con nặng.

Định nghĩa **nút con nhẹ (light child)** là tất cả các nút con còn lại.

Cạnh nối từ nút hiện tại đến nút con nặng được gọi là **cạnh nặng (heavy edge)**.

Cạnh nối đến các nút con nhẹ khác được gọi là **cạnh nhẹ (light edge)**.

Một số cạnh nặng nối tiếp nhau đầu-đuôi tạo thành một **chuỗi nặng (heavy chain)**.

Coi các nút đứng lẻ loi một mình cũng là một chuỗi nặng, khi đó toàn bộ cây được phân rã thành một số chuỗi nặng.

Như hình minh họa:

![HLD](./images/hld-1.svg)

## Cài đặt

Bài viết này sử dụng hai lượt DFS để cài đặt Heavy-Light Decomposition. Mã giả như sau:

Lượt DFS thứ nhất ghi nhận nút cha ($\textit{father}$), độ sâu ($\textit{depth}$), kích thước cây con ($\textit{size}$), và nút con nặng ($\textit{hson}$) của mỗi nút.

$$
\begin{array}{l}
\text{TREE-BUILD }(u,\textit{dep}) \\
\begin{array}{ll}
1 & u.\textit{hson}\gets 0 \\
2 & u.\textit{hson}.\textit{size}\gets 0 \\
3 & u.\textit{depth}\gets \textit{dep} \\
4 & u.\textit{size}\gets 1 \\
5 & \textbf{for }\text{each son }v\text{ of }u \\
6 & \qquad u.\textit{size}\gets u.\textit{size} + \text{TREE-BUILD }(v,\textit{dep}+1) \\
7 & \qquad v.\textit{father}\gets u \\
8 & \qquad \textbf{if }v.\textit{size}> u.\textit{hson}.\textit{size} \\
9 & \qquad \qquad u.\textit{hson}\gets v \\
10 & \textbf{return } u.\textit{size}
\end{array}
\end{array}
$$

Lượt DFS thứ hai ghi nhận đỉnh đầu của chuỗi chứa nút hiện tại ($\textit{top}$, cần khởi tạo là chính nút đó), thứ tự DFS khi ưu tiên duyệt cạnh nặng trước ($\textit{dfn}$), và chỉ số nút tương ứng với thứ tự DFS ($\textit{rank}$).

$$
\begin{array}{l}
\text{TREE-DECOMPOSITION }(u,\textit{top}) \\
\begin{array}{ll}
1 & u.\textit{top}\gets \textit{top} \\
2 & \textit{tot}\gets \textit{tot}+1\\
3 & u.\textit{dfn}\gets \textit{tot} \\
4 & \textit{rank}(\textit{tot})\gets u \\
5 & \textbf{if }u.\textit{hson}\text{ is not }0 \\
6 & \qquad \text{TREE-DECOMPOSITION }(u.\textit{hson},\textit{top}) \\
7 & \qquad \textbf{for }\text{each son }v\text{ of }u \\
8 & \qquad \qquad \textbf{if }v\text{ is not }u.\textit{hson} \\
9 & \qquad \qquad \qquad \text{TREE-DECOMPOSITION }(v,v) 
\end{array}
\end{array}
$$

Dưới đây là phần cài đặt mã nguồn.

Trước tiên, ta đưa ra một số ký hiệu:

-   $\operatorname{fa}(x)$ biểu thị nút cha của nút $x$ trên cây.
-   $\operatorname{dep}(x)$ biểu thị độ sâu của nút $x$ trên cây.
-   $\operatorname{siz}(x)$ biểu thị số lượng nút trong cây con của nút $x$.
-   $\operatorname{son}(x)$ biểu thị **nút con nặng** của nút $x$.
-   $\operatorname{top}(x)$ biểu thị nút đầu của **chuỗi nặng** chứa nút $x$ (nút có độ sâu nhỏ nhất trên chuỗi).
-   $\operatorname{dfn}(x)$ biểu thị **thứ tự DFS** của nút $x$, cũng là chỉ số của nó trong Cây phân đoạn (Segment Tree).
-   $\operatorname{rnk}(x)$ biểu thị chỉ số nút tương ứng với thứ tự DFS, ta có $\operatorname{rnk}(\operatorname{dfn}(x))=x$.

Ta thực hiện hai lượt DFS để tiền xử lý các giá trị này, trong đó lượt DFS thứ nhất tính $\operatorname{fa}(x)$, $\operatorname{dep}(x)$, $\operatorname{siz}(x)$, $\operatorname{son}(x)$, còn lượt DFS thứ hai tính $\operatorname{top}(x)$, $\operatorname{dfn}(x)$, $\operatorname{rnk}(x)$.

```cpp
void dfs1(int u, int f) {
  fa[u] = f, dep[u] = dep[f] + 1, siz[u] = 1;
  for (auto v : G[u]) {
    if (v == f) continue;
    dfs1(v, u);
    siz[u] += siz[v];
    if (siz[v] > siz[son[u]]) son[u] = v;
  }
}

void dfs2(int u, int ftop) {
  top[u] = ftop, dfn[u] = ++idx, rnk[idx] = u;
  if (son[u]) dfs2(son[u], ftop);
  for (auto v : G[u])
    if (v != son[u] && v != fa[u]) dfs2(v, v);
}
```

## Tính chất của Heavy-Light Decomposition

**Mỗi nút trên cây thuộc về một và chỉ một chuỗi nặng**.

Nút bắt đầu của một chuỗi nặng chắc chắn không phải là nút con nặng (vì nút đầu chuỗi nặng hoặc là gốc cây, hoặc là nút con nhẹ của nút cha).

Tất cả các chuỗi nặng **phân hoạch hoàn toàn** toàn bộ cây.

Khi phân rã, do **ưu tiên duyệt cạnh nặng trước**, nên trên thứ tự DFS cuối cùng của cây, thứ tự DFS trong cùng một chuỗi nặng là liên tiếp. Dãy sau khi sắp xếp theo DFN chính là các chuỗi đã được phân rã.

Thứ tự DFS trong một cây con là liên tiếp.

Có thể thấy, khi đi xuống qua một **cạnh nhẹ**, kích thước cây con hiện tại sẽ giảm đi ít nhất một nửa.

Do đó, đối với bất kỳ đường đi nào trên cây, nếu tách nó thành hai phần đi xuống từ [LCA](./lca.md) sang hai phía, mỗi phía đi qua tối đa $O(\log n)$ cạnh nhẹ; vì vậy, mọi đường đi trên cây đều có thể tách thành không quá $O(\log n)$ chuỗi nặng.

??? info "Cách tạo test đánh bại HLD một cách có cơ sở"
    Trong trường hợp thông thường, hằng số của $O(\log n)$ trong HLD không lớn nên rất khó để làm nó chạy quá thời gian (TLE); nếu muốn tạo test khó, chỉ có thể dựng cây nhị phân có độ sâu nhỏ.
    
    Do đó ta có thể cân nhắc phương án dung hòa.
    
    Ta dựng một cây nhị phân gồm $\sqrt{n}$ nút. Với mỗi cạnh nối từ một nút đến con của nó, ta thay thế bằng một chuỗi có độ dài $\sqrt{n}$.
    
    Làm như vậy, ta có thể đẩy số lần chuyển đổi giữa chuỗi nhẹ và chuỗi nặng của các truy vấn ngẫu nhiên lên trung bình $\frac{\log n}{2}$ lần, đồng thời cây có độ sâu $O(\sqrt{n} \log n)$.
    
    Thêm một số lá ngẫu nhiên vào có vẻ có thể đánh bại HLD. Tuy nhiên do hằng số của HLD nhỏ nên vẫn có khả năng không đánh bại được.

## Ứng dụng thường gặp

### Duy trì thông tin trên đường đi

Dùng HLD để tính tổng trọng số trên đường đi giữa hai điểm trên cây, mã giả như sau:

$$
\begin{array}{l}
\text{TREE-PATH-SUM }(u,v) \\
\begin{array}{ll}
1 & \textit{tot}\gets 0 \\
2 & \textbf{while }u.\textit{top}\text{ is not }v.\textit{top} \\
3 & \qquad \textbf{if }u.\textit{top}.\textit{depth}< v.\textit{top}.\textit{depth} \\
4 & \qquad \qquad \text{SWAP}(u, v) \\
5 & \qquad \textit{tot}\gets \textit{tot} + \text{sum of values between }u\text{ and }u.\textit{top} \\
6 & \qquad u\gets u.\textit{top}.\textit{father} \\
7 & \textit{tot}\gets \textit{tot} + \text{sum of values between }u\text{ and }v \\
8 & \textbf{return } \textit{tot} 
\end{array}
\end{array}
$$

Thứ tự DFS trên một chuỗi là liên tiếp, nên có thể dùng Cây phân đoạn (Segment Tree) hoặc Cây chỉ số nhị phân (Fenwick Tree / BIT) để duy trì.

Mỗi lần chọn chuỗi có đỉnh đầu sâu hơn để nhảy lên trên, cho đến khi hai điểm nằm trên cùng một chuỗi.

Cấu trúc nhảy chuỗi tương tự cũng áp dụng để duy trì và thống kê các thông tin khác trên đường đi.

### Duy trì thông tin trên cây con

Đôi khi đề bài yêu cầu duy trì thông tin trên cây con, ví dụ như tăng trọng số của tất cả các nút trong cây con gốc $x$ lên $v$.

Trong DFS, thứ tự DFS của các nút trong một cây con là liên tiếp.

Mỗi nút ghi nhận `bottom` biểu thị nút ở cuối đoạn liên tiếp của cây con chứa nó.

Như vậy, thông tin trên cây con được chuyển thành thông tin trên một đoạn liên tiếp.

### Tìm tổ tiên chung gần nhất (LCA)

Liên tục nhảy lên theo chuỗi nặng; khi nhảy đến cùng một chuỗi nặng, nút có độ sâu nhỏ hơn chính là LCA.

Khi nhảy lên chuỗi nặng, cần nhảy nút có đỉnh đầu chuỗi nặng sâu hơn trước.

Mã nguồn tham khảo:

```cpp
int lca(int u, int v) {
  while (top[u] != top[v]) {
    if (dep[top[u]] > dep[top[v]])
      u = fa[top[u]];
    else
      v = fa[top[v]];
  }
  return dep[u] > dep[v] ? v : u;
}
```

### Thao tác đổi gốc (Rerooting)

Xét một lớp bài toán mới: ngoài các thao tác cơ bản mà HLD hỗ trợ, có thêm thao tác đổi gốc.

Do thông tin mà HLD duy trì là tĩnh, không hỗ trợ thay đổi cấu trúc cây động. Đồng thời, không thể tiền xử lý lại toàn bộ thông tin sau mỗi lần đổi gốc vì độ phức tạp quá cao. Do đó, cần tận dụng triệt để thông tin đã có từ trước để giải quyết thao tác đổi gốc.

Đối với thao tác cập nhật và truy vấn đường đi, vì đường đi đơn giữa hai đỉnh trên cây là duy nhất nên không thay đổi khi đổi gốc, ta xử lý giống như bình thường.

Đối với thao tác cập nhật và truy vấn cây con, ý tưởng chung là ánh xạ cây con sau khi đổi gốc về cây con trên cây ban đầu. Điều này đòi hỏi phải xét các trường hợp về vị trí tương đối giữa gốc của cây con đang thao tác, gốc của toàn bộ cây sau khi đổi gốc, và gốc của cây ban đầu. Chi tiết cụ thể xem tại [ví dụ bên dưới: 「LOJ 139. Heavy-Light Decomposition」](#bai-tap-vi-du).

## Bài tập ví dụ

Phần này minh họa cách áp dụng Heavy-Light Decomposition thông qua các bài tập ví dụ. Đầu tiên là một bài mẫu cơ bản.

???+ example "[「ZJOI2008」Thống kê trên cây](https://loj.ac/problem/10138)"
    Cho một cây tĩnh gồm $n$ nút, mỗi nút có một trọng số, thực hiện tổng cộng $q$ thao tác thuộc ba loại:
    
    1.  Thay đổi trọng số của một nút đơn lẻ;
    2.  Truy vấn trọng số lớn nhất trên đường đi từ $u$ đến $v$;
    3.  Truy vấn tổng trọng số trên đường đi từ $u$ đến $v$.
    
    Đảm bảo $1\le n\le 30000$, $0\le q\le 200000$.

??? note "Lời giải"
    Theo đề bài và các tính chất đã nêu ở trên, Cây phân đoạn (Segment Tree) cần hỗ trợ ba thao tác:
    
    1.  Cập nhật một điểm;
    2.  Truy vấn giá trị lớn nhất trên đoạn;
    3.  Truy vấn tổng trên đoạn.
    
    Cập nhật một điểm rất dễ cài đặt.
    
    Do thứ tự DFS của một cây con là liên tiếp (dù có dùng HLD hay không đều như vậy), việc cập nhật cây con của một nút chỉ cần cập nhật đoạn thứ tự DFS liên tiếp tương ứng.
    
    Vấn đề là làm thế nào để cập nhật/truy vấn đường đi giữa hai nút.
    
    Hãy nhớ lại cách chúng ta dùng **Nâng nhị phân (Binary Lifting) để tìm LCA**. Đầu tiên, ta **đưa hai nút lên cùng một độ sâu, sau đó cho cả hai nút cùng nhảy lên**. Với HLD, ta cũng có thể dùng tư tưởng tương tự.
    
    Trong quá trình nhảy lên, nếu nút hiện tại nằm trên chuỗi nặng, nhảy lên đỉnh đầu của chuỗi nặng đó; nếu nút hiện tại không nằm trên chuỗi nặng (tức đang ở đầu chuỗi), nhảy lên nút cha một bước. Lặp lại như vậy cho đến khi hai nút trùng nhau (nằm trên cùng một chuỗi nặng). Trên đường đi, cập nhật/truy vấn thông tin các đoạn tương ứng.
    
    Với mỗi truy vấn, đi qua tối đa $O(\log n)$ chuỗi nặng, độ phức tạp của Cây phân đoạn trên mỗi chuỗi nặng là $O(\log n)$, do đó tổng độ phức tạp thời gian là $O(n\log n+q\log^2 n)$. Trên thực tế, số lượng chuỗi nặng khó đạt tới $O(\log n)$ (chỉ có thể đạt tối đa trên cây nhị phân đầy đủ), nên HLD thường có hằng số khá nhỏ.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/hld/hld_1.cpp"
    ```

Tiếp theo là một bài mẫu Heavy-Light Decomposition có thao tác đổi gốc.

???+ example "[LOJ 139. Heavy-Light Decomposition](https://loj.ac/p/139)"
    Cho một cây gồm $n$ nút (gốc ban đầu là $1$), yêu cầu hỗ trợ $m$ thao tác sau:
    
    -   Đổi gốc: đặt nút $u$ làm gốc mới của cây.
    -   Cập nhật trọng số trên đường đi: tăng trọng số của tất cả các nút trên đường đi giữa nút $u$ và nút $v$ (bao gồm cả hai nút này) thêm $w$.
    -   Cập nhật trọng số trên cây con: tăng trọng số của tất cả các nút trong cây con gốc $u$ thêm $w$.
    -   Truy vấn đường đi: tính tổng trọng số của tất cả các nút trên đường đi giữa nút $u$ và nút $v$ (bao gồm cả hai nút này).
    -   Truy vấn cây con: tính tổng trọng số của tất cả các nút trong cây con gốc $u$.
    
    $1 \le n,m \le 10^5$.

??? note "Lời giải"
    Trước tiên, chạy DFS với gốc là $1$ để tiền xử lý các thông tin cần thiết cho HLD. Để thuận tiện diễn đạt, gọi cây có gốc là $1$ là "cây ban đầu", và cây sau khi trải qua một số thao tác đổi gốc là "cây hiện tại". Trong quá trình thao tác, cần duy trì biến $\textit{root}$ là gốc của cây hiện tại. Vì Cây phân đoạn lưu trữ thông tin theo thứ tự DFS của cây ban đầu, nên mỗi khi truy vấn hoặc cập nhật, ta cần chuyển đổi thao tác trên cây hiện tại về cây ban đầu.
    
    Với thao tác đổi gốc, ta chỉ cần gán $\textit{root}\gets u$. Với thao tác trên đường đi, vì việc đổi gốc không làm thay đổi đường đi nên ta thực hiện trực tiếp thao tác tương ứng trên cây ban đầu.
    
    Trọng tâm là xử lý bài toán thao tác trên cây con. Ta xét các trường hợp dựa trên vị trí tương đối giữa $u$ và $\textit{root}$:
    
    -   $u = \textit{root}$: Đây là trường hợp đặc biệt nhất, tương đương với việc thao tác trên toàn bộ cây. Khi đó, chỉ cần gắn nhãn hoặc truy vấn đáp án trực tiếp tại nút gốc của Cây phân đoạn.
    -   $u$ là tổ tiên của $\textit{root}$ trên cây ban đầu, tức là $u$ nằm trên đường đi đơn từ $1$ đến $\textit{root}$.
    
        Đây là trường hợp cần chú ý nhất. Định nghĩa $v$ là điểm có độ sâu nhỏ nhất (khác $u$) trên đường đi đơn từ $u$ đến $\textit{root}$ trên cây ban đầu; có thể thấy phần nằm ngoài $v$ và cây con của $v$ trên cây ban đầu chính là $u$ và cây con của $u$ trên cây hiện tại.
    
        Xét cách tìm $v$ một cách hiệu quả. Trước tiên ta gán $v\gets\textit{root}$, sau đó nhảy lên theo các chuỗi nặng cho đến khi $\operatorname{dep}(\operatorname{top}(v))\le\operatorname{dep}(u)+1$.
    
        -   Nếu $\operatorname{dep}(\operatorname{top}(v))=\operatorname{dep}(u)+1$, gán $v\gets\operatorname{top}(v)$. Khi đó, $v$ là một nút con nhẹ của $u$.
        -   Nếu $\operatorname{dep}(\operatorname{top}(v))<\operatorname{dep}(u)+1$, tức là $\operatorname{dep}(\operatorname{top}(v))\le \operatorname{dep}(u)$, điều này cho thấy $u$ và $v$ nằm trên cùng một chuỗi nặng. Theo tính chất thứ tự DFS liên tiếp trên cùng một chuỗi nặng, nút $v$ cần tìm chắc chắn thỏa mãn $\operatorname{dfn}(v)=\operatorname{dfn}(u)+1$. Vì vậy, có thể gán $v\gets\operatorname{rnk}(\operatorname{dfn}(u)+1)$.
    
        Chú ý rằng hai trường hợp này có thể gộp lại: sau khi nhảy xong có thể gán trực tiếp
    
        $$
        v\gets\operatorname{rnk}(\operatorname{dfn}(\operatorname{top}(v))+\operatorname{dep}(u)+1-\operatorname{dep}(\operatorname{top}(v))).
        $$
    
        Dễ dàng kiểm chứng rằng $v$ tìm được bằng biểu thức này tương đương với $v$ tìm được khi chia trường hợp. Trong mã nguồn tham khảo đã sử dụng biểu thức này.
    
        Do cây con của $v$ bao phủ đoạn $[\operatorname{dfn}(v),\operatorname{dfn}(v)+\operatorname{siz}(v))$, nên ta chỉ cần thao tác trên $[1,\operatorname{dfn}(v))\cup[\operatorname{dfn}(v)+\operatorname{siz}(v),n]$.
    -   Các trường hợp khác: có thể thấy thao tác đổi gốc không ảnh hưởng đến cây con của $u$, ta duy trì theo cách thông thường.
    
    Độ phức tạp của cách làm này giống với khi không có thao tác đổi gốc, đều là $O(n\log^2 n)$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/hld/hld_4.cpp"
    ```

Cuối cùng là một bài toán tương tác (interactive), cũng là một ứng dụng phi truyền thống của HLD.

???+ example "[Nauuo and Binary Tree](https://loj.ac/problem/6669)"
    Cho một cây nhị phân gốc $1$, bạn có thể hỏi khoảng cách giữa hai nút bất kỳ, hãy tìm nút cha của mỗi nút.
    
    Số lượng nút không quá $3000$, bạn có thể thực hiện tối đa $30000$ lần hỏi.

??? note "Lời giải"
    Trước tiên có thể xác định độ sâu của mỗi nút thông qua $n-1$ lần hỏi.
    
    Sau đó xét việc xác định nút cha của từng nút theo thứ tự độ sâu tăng dần; như vậy khi xác định nút cha của một nút thì tất cả các tổ tiên của nó chắc chắn đều đã biết.
    
    Trước khi xác định nút cha của một nút, ta tiến hành Heavy-Light Decomposition trên phần cây đã biết.
    
    Để tìm vị trí của nút $k$ trong cây con $u$, ta có thể hỏi khoảng cách giữa $k$ và đầu mút dưới của chuỗi nặng chứa $u$, từ đó xác định sâu hơn vị trí của $k$, cụ thể xem hình minh họa:
    
    ![](./images/hld-2.svg)
    
    Trong đó đường nét đứt màu đỏ là một chuỗi nặng, $d$ là kết quả truy vấn tức $\textit{dis}(k, \textit{bot}(u))$, độ sâu của $v$ là $(\textit{dep}(k)+\textit{dep}(\textit{bot}(u))-d)/2$.
    
    Khi đó, nếu $v$ chỉ có một nút con thì cha của $k$ chính là $v$; ngược lại ta có thể đệ quy tìm cha của $k$ trong cây con của $w$.
    
    Độ phức tạp thời gian là $O(n^2)$, độ phức tạp số lần hỏi là $O(n\log n)$.
    
    Cụ thể, gọi $T(n)$ là số lần hỏi cần thiết trong trường hợp xấu nhất để tìm vị trí một nút mới trong cây kích thước $n$, ta có:
    
    $$
    T(n)\le
    \begin{cases}
    0&n=1\\
    T\left(\left\lfloor\frac{n-1}2\right\rfloor\right)+1&n\ge2
    \end{cases}
    $$
    
    $2999+\sum_{i=1}^{2999}T(i)\le 29940$. Thực tế cận trên này có thể đạt được bằng cách tạo test cố ý, tuy nhiên chỉ cần thêm một chút nhiễu ngẫu nhiên (như dùng thuật toán sắp xếp không ổn định khi sắp xếp theo độ sâu), số lần hỏi rất khó vượt quá $21000$ lần.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/hld/hld_2.cpp"
    ```

## Long-Chain Decomposition (Phân rã chuỗi dài)

Long-Chain Decomposition về bản chất là một cách phân rã chuỗi khác.

Định nghĩa **nút con nặng (heavy child)** là nút con có độ sâu cây con lớn nhất trong số các nút con của nút hiện tại. Nếu có nhiều nút con có độ sâu cây con lớn nhất, chọn bất kỳ một nút. Nếu không có nút con nào, nút đó không có nút con nặng.

Định nghĩa **nút con nhẹ (light child)** là các nút con còn lại.

Cạnh nối từ nút hiện tại đến nút con nặng được gọi là **cạnh nặng (heavy edge)**.

Cạnh nối đến các nút con nhẹ khác được gọi là **cạnh nhẹ (light edge)**.

Một số cạnh nặng nối tiếp nhau đầu-đuôi tạo thành một **chuỗi nặng (heavy chain)**.

Coi các nút đứng lẻ loi một mình cũng là một chuỗi nặng, khi đó toàn bộ cây được phân rã thành một số chuỗi nặng.

Như hình minh họa (cách phân rã này có thể xem như Heavy-Light Decomposition hoặc Long-Chain Decomposition):

![HLD](./images/hld-1.svg)

Cách cài đặt Long-Chain Decomposition tương tự như Heavy-Light Decomposition, nên không trình bày lại ở đây.

### Ứng dụng thường gặp

Trước tiên, ta nhận thấy trong Long-Chain Decomposition, số lần chuyển qua cạnh nhẹ trên đường đi từ một nút đến gốc ở mức $\sqrt{n}$.

??? info "Cách tạo test để tối đa hóa số lần chuyển cạnh nhẹ - nặng"
    Ta có thể dựng một cây nhị phân $T$ như sau:
    
    Giả sử tham số của cây nhị phân cần dựng là $D$.
    
    Nếu $D \neq 0$, dựng một cây nhị phân có tham số $D-1$ ở nút con trái, và dựng một chuỗi có độ dài $2D-1$ ở nút con phải.
    
    Nếu $D = 0$, ta dựng trực tiếp một nút lá đơn lẻ và kết thúc lời gọi.
    
    Cách dựng như vậy chắc chắn khiến đường đi từ nút lá đơn lẻ đó đến gốc toàn bộ là cạnh nhẹ và cần số lượng nút ở mức $D^2$.
    
    Chỉ cần chọn $D=\sqrt{n}$.

#### Tối ưu hóa Quy hoạch động (DP) bằng Long-Chain Decomposition

Thông thường, các bài toán Quy hoạch động (DP) có thể tối ưu bằng Long-Chain Decomposition sẽ có một chiều trạng thái là chiều độ sâu.

Ta có thể cân nhắc sử dụng Long-Chain Decomposition để tối ưu hóa Quy hoạch động trên cây.

Cụ thể, trạng thái của mỗi nút kế thừa trực tiếp trạng thái từ nút con nặng của nó, đồng thời gộp trực tiếp (vét cạn) trạng thái DP của các nút con nhẹ vào.

???+ example "[Codeforces 1009 F. Dominant Indices](http://codeforces.com/contest/1009/problem/F)"
    Cho một cây có gốc gồm $n$ đỉnh, lấy đỉnh $1$ làm gốc.
    
    Định nghĩa mảng độ sâu của đỉnh $x$ là một dãy vô hạn $[d_{x, 0}, d_{x, 1}, d_{x, 2}, \dots]$, trong đó $d_{x, i}$ biểu thị số lượng đỉnh $y$ thỏa mãn hai điều kiện sau:
    
    -   $x$ là tổ tiên của $y$;
    -   Đường đi đơn từ $x$ đến $y$ đi qua đúng $i$ cạnh.
    
    Chỉ số trội (dominant index) của mảng độ sâu của đỉnh $x$ (gọi tắt là chỉ số trội của đỉnh $x$) được định nghĩa là một chỉ số $j$ thỏa mãn:
    
    -   Với mọi $k < j$, đều có $d_{x, k} < d_{x, j}$;
    -   Với mọi $k > j$, đều có $d_{x, k} \le d_{x, j}$.
    
    Hãy tính chỉ số trội của mỗi đỉnh trong cây.

??? note "Lời giải"
    Đặt $f_{i,j}$ là số nút trong cây con gốc $i$ có khoảng cách tới $i$ bằng $j$.
    
    Nếu chuyển trạng thái trực tiếp, độ phức tạp thời gian là $O(n^2)$.
    
    Mỗi lần chuyển trạng thái, kế thừa trực tiếp mảng DP và đáp án của nút con nặng, rồi cập nhật trên cơ sở đó.
    
    Trước tiên ta cần chèn một phần tử $1$ vào đầu mảng DP của nút con nặng, phần tử này đại diện cho nút hiện tại.
    
    Sau đó ta gộp trực tiếp mảng DP của tất cả các nút con nhẹ vào mảng DP của nút hiện tại.
    
    Chú ý rằng độ dài mảng DP của một nút con nhẹ bằng độ dài chuỗi nặng chứa nút con nhẹ đó, mà tổng độ dài tất cả các chuỗi nặng là $n$.
    
    Nói cách khác, tổng độ phức tạp thời gian của việc gộp trực tiếp các nút con nhẹ là $O(n)$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/hld/hld_3.cpp"
    ```

Lưu ý rằng thông thường bộ nhớ của mảng DP được cấp phát chung cho cả một chuỗi nặng, các nút khác nhau trên chuỗi sẽ có con trỏ vị trí đầu khác nhau.

Độ dài mảng DP có thể tính dựa theo nút sâu nhất trong cây con.

Tất nhiên, kỹ thuật tối ưu DP bằng Long-Chain Decomposition còn rất nhiều, bao gồm nhưng không giới hạn ở việc gắn nhãn (lazy propagation), v.v. Ở đây không đi sâu thêm.

Tham khảo [blog của ZushuYu](https://www.cnblogs.com/zhoushuyu/p/9468669.html).

#### Tìm tổ tiên bậc $k$ bằng Long-Chain Decomposition

Tức là truy vấn nút nhận được khi nhảy từ một nút lên nút cha $k$ lần.

Trước tiên giả sử đã tiền xử lý tổ tiên bậc $2^i$ của mỗi nút.

Giờ giả sử đã tìm được tổ tiên bậc $2^i$ của nút cần truy vấn sao cho $2^i \le k < 2^{i+1}$.

Ta xét việc tìm các nút trên chuỗi nặng chứa nó và đưa vào bảng theo độ sâu. Giả sử độ dài chuỗi nặng là $d$.

Đồng thời, khi tiền xử lý ta tìm tổ tiên bậc $1$ đến $d$ của nút gốc mỗi chuỗi nặng, cũng đưa vào bảng.

Theo tính chất của Long-Chain Decomposition, $k-2^i \le 2^i \leq d$, nói cách khác, ta có thể tìm được tổ tiên bậc $k$ của nút này trong $O(1)$ trên bảng của chuỗi nặng đó.

Tiền xử lý cần dùng nâng nhị phân để tính tổ tiên bậc $2^i$, đồng thời cần tiền xử lý bảng tương ứng cho mỗi chuỗi nặng.

Độ phức tạp tiền xử lý là $O(n\log n)$, độ phức tạp truy vấn là $O(1)$.

## Bài tập

-   [「Luogu P3379」【Mẫu】Tổ tiên chung gần nhất (LCA)](https://www.luogu.com.cn/problem/P3379) (Tìm LCA bằng HLD không cần cấu trúc dữ liệu, có thể dùng để luyện tập)
-   [「JLOI2014」Ngôi nhà mới của sóc](https://loj.ac/problem/2236) (Tất nhiên cũng có thể dùng mảng hiệu trên cây)
-   [「HAOI2015」Thao tác trên cây](https://loj.ac/problem/2125)
-   [「Luogu P3384」【Mẫu】Heavy-Light Decomposition](https://www.luogu.com.cn/problem/P3384)
-   [「Luogu P1505」\[Đội tuyển quốc gia\] Du lịch](https://www.luogu.com.cn/problem/P1505)
-   [「NOI2015」Trình quản lý gói](https://uoj.ac/problem/128)
-   [「SDOI2011」Tô màu](https://www.luogu.com.cn/problem/P2486)
-   [「SDOI2014」Du lịch](https://hydro.ac/p/bzoj-P3531)
-   [「Luogu P3979」Vương quốc xa xôi](https://www.luogu.com.cn/problem/P3979)
-   [「POI2014」Hotel bản nâng cao](https://hydro.ac/p/bzoj-P4543) (Tối ưu DP bằng Long-Chain Decomposition)
-   [Công lược](https://hydro.ac/p/bzoj-P3252) (Tối ưu Tham lam bằng Long-Chain Decomposition)
