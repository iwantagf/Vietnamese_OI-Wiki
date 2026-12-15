Đồ thị dây cung là một loại đồ thị đặc biệt, nhiều bài toán NP-Hard trên đồ thị tổng quát đều có thuật toán độ phức tạp thời gian tuyến tính ưu việt trên đồ thị dây cung.

## Một số định nghĩa và tính chất

**Đồ thị con**: Đồ thị có tập đỉnh và tập cạnh đều là tập con của tập đỉnh và tập cạnh của đồ thị ban đầu.

**Đồ thị con cảm sinh**: Đồ thị có tập đỉnh là tập con của tập đỉnh đồ thị ban đầu, tập cạnh là tất cả các cạnh thỏa mãn **cả hai đầu mút đều nằm trong tập đỉnh được chọn**.

**Clique**: Đồ thị con đầy đủ.

**Clique cực đại**: Clique không phải là đồ thị con của bất kỳ clique nào khác.

**Clique lớn nhất**: Clique có số đỉnh lớn nhất.

**Chỉ số clique**: Số đỉnh của clique lớn nhất, ký hiệu là $\omega(G)$.

**Tô màu tối thiểu**: Tô màu các đỉnh bằng số màu ít nhất sao cho hai đỉnh được nối bởi mọi cạnh có màu khác nhau.

**Sắc số**: Số màu của phép tô màu tối thiểu, ký hiệu là $\chi(G)$.

**Tập độc lập lớn nhất**: Tập đỉnh lớn nhất sao cho hai đỉnh bất kỳ trong tập không có cạnh nối trực tiếp với nhau. Kích thước của tập hợp này được ký hiệu là $\alpha(G)$.

**Phủ clique tối thiểu**: Dùng số clique ít nhất để phủ toàn bộ các đỉnh. Số lượng clique sử dụng được ký hiệu là $\kappa(G)$.

**Dây cung**: Cạnh nối hai đỉnh không kề nhau trong một chu trình.

**Đồ thị dây cung**: Đồ thị mà mọi chu trình có độ dài lớn hơn $3$ đều có một dây cung được gọi là đồ thị dây cung.

**Lemma 1**: Chỉ số clique $\omega(G)\le \chi(G)$ sắc số.

Chứng minh: Xét việc tô màu riêng đồ thị con cảm sinh của clique lớn nhất, cần ít nhất $\omega(G)$ màu.

**Lemma 2**: Kích thước tập độc lập lớn nhất $\alpha(G)\le \kappa(G)$ số clique phủ tối thiểu.

Chứng minh: Trong mỗi clique có thể chọn tối đa một đỉnh.

**Lemma 3**: Mọi đồ thị con cảm sinh của đồ thị dây cung chắc chắn là đồ thị dây cung.

Chứng minh: Nếu đồ thị dây cung có một đồ thị con cảm sinh không phải là đồ thị dây cung, điều đó có nghĩa là trên đồ thị con cảm sinh này tồn tại một chu trình không dây cung có độ dài lớn hơn $3$. Khi đó, bất kể đồ thị ban đầu như thế nào (thêm cạnh ra sao) cũng không thể làm cho đồ thị ban đầu là đồ thị dây cung, mâu thuẫn.

**Lemma 4**: Mọi đồ thị con cảm sinh của đồ thị dây cung chắc chắn không thể là một chu trình có số đỉnh lớn hơn $3$.

Chứng minh: Một chu trình có số đỉnh lớn hơn $3$ không phải là đồ thị dây cung, áp dụng định lý trên là được.

## Kiểm tra đồ thị dây cung

### Phát biểu bài toán

Cho một đồ thị vô hướng, kiểm tra xem nó có phải là đồ thị dây cung hay không.

### Tập cắt đỉnh

Đối với hai đỉnh $u,v$ trên đồ thị $G$, định nghĩa **tập cắt đỉnh** giữa hai đỉnh này là tập đỉnh thỏa mãn sau khi xóa tập này đi, hai đỉnh $u,v$ không còn liên thông với nhau. Nếu mọi tập con thực sự của một tập cắt đỉnh giữa hai đỉnh $u,v$ đều không phải là tập cắt đỉnh, thì tập cắt đỉnh đó được gọi là **tập cắt đỉnh cực tiểu**.

**Lemma 5**: Tập cắt đỉnh cực tiểu của đồ thị đối với $u,v$ chia đồ thị ban đầu thành một số thành phần liên thông. Giả sử thành phần liên thông chứa $u$ là $V_1$, thành phần liên thông chứa $v$ là $V_2$, khi đó với mọi đỉnh $a$ thuộc tập cắt đỉnh cực tiểu, $N(a)$ chắc chắn chứa các đỉnh trong cả $V_1$ và $V_2$.

Chứng minh: Nếu $N(a)$ chỉ chứa các đỉnh thuộc tối đa một trong hai thành phần liên thông $V_1$ hoặc $V_2$, thì khi xóa đỉnh $a$ khỏi tập cắt đỉnh, hai đỉnh vẫn không liên thông, suy ra tập cắt đỉnh ban đầu không phải là tập cắt đỉnh cực tiểu.

**Lemma 6**: Đồ thị con cảm sinh của tập cắt đỉnh cực tiểu giữa hai đỉnh bất kỳ trên đồ thị dây cung chắc chắn là một clique.

Chứng minh: Khi kích thước tập cắt đỉnh cực tiểu $\le 1$, đồ thị con cảm sinh chắc chắn là một clique.

Ngược lại, giả sử trên tập cắt đỉnh cực tiểu có hai đỉnh $x,y$. Theo **Lemma 5**, trong $N(x)$ có các đỉnh thuộc $V_1,V_2$, gọi là $x_1,x_2$; tương tự, gọi là $y_1,y_2$. Lưu ý rằng có thể xảy ra $x_1=y_1,x_2=y_2$.

Vì $V_1,V_2$ đều là các thành phần liên thông, nên tồn tại đường đi ngắn nhất giữa hai cặp đỉnh $x_1,y_1$ và $x_2,y_2$. Giả sử đường đi ngắn nhất của $x,y$ bên trong $V_1,V_2$ lần lượt là $x-x_1\sim y_1-y$ và $x-x_2\sim y_2-y$, khi đó trên đồ thị tồn tại một chu trình $x-x_1\sim y_1-y-y_2\sim x_2-x$. Kích thước của chu trình này chắc chắn $\ge 4$, theo định nghĩa đồ thị dây cung, lúc này trên chu trình chắc chắn tồn tại một dây cung.

Nếu dây cung này nối hai thành phần liên thông $V_1,V_2$, thì tập đỉnh không phải là tập cắt đỉnh. Nếu dây cung này nối hai đỉnh bên trong cùng một thành phần liên thông hoặc nối một đỉnh bên trong một thành phần liên thông với một đỉnh trên tập cắt đỉnh, thì đều không thỏa mãn tính chất đường đi ngắn nhất. Do đó dây cung này chỉ có thể nối hai đỉnh $x,y$.

Từ đó, chứng minh được hai đỉnh bất kỳ trong mỗi tập cắt đỉnh cực tiểu của đồ thị dây cung đều có cạnh nối trực tiếp với nhau, nên tính chất được chứng minh.

### Đỉnh đơn hình

Giả sử $N(x)$ biểu thị tập các đỉnh kề với đỉnh $x$. Nếu đồ thị con cảm sinh của tập đỉnh $\{x\}+N(x)$ là một clique, thì đỉnh $x$ được gọi là đỉnh đơn hình.

**Lemma 7**: Bất kỳ đồ thị dây cung nào cũng có ít nhất một đỉnh đơn hình, đồ thị dây cung không phải đồ thị đầy đủ có ít nhất hai đỉnh đơn hình không kề nhau.

Chứng minh: Quy nạp toán học. Xét riêng từng thành phần liên thông.

Cơ sở quy nạp: Khi đồ thị đẳng cấu với đồ thị đầy đủ, mọi đỉnh trên đồ thị đều là đỉnh đơn hình. Khi số đỉnh của đồ thị $\le 3$, bổ đề đúng.

Nếu số đỉnh trên đồ thị $\ge 4$ và đồ thị không phải đồ thị đầy đủ, biết chắc chắn tồn tại $u,v$ sao cho $(u,v)\notin E$. Giả sử $I$ là tập cắt đỉnh cực tiểu của đồ thị đối với $u,v$. Giả sử $A,B$ lần lượt là các thành phần liên thông chứa $u,v$ trên đồ thị con cảm sinh sau khi xóa $I$. Do tính đối xứng của bài toán, ta chỉ xét phía $A$, đặt $L=A+I$. Nếu $L$ là đồ thị đầy đủ, thì $u$ là đỉnh đơn hình; nếu không, vì $L$ là đồ thị con cảm sinh của đồ thị ban đầu nên chắc chắn cũng là đồ thị dây cung, do đó có hai đỉnh đơn hình không kề nhau. Vì $I$ là một clique nên mọi cặp đỉnh trên đó đều kề nhau, suy ra trong $A$ chắc chắn có một đỉnh đơn hình. Đỉnh đơn hình này khi mở rộng ra toàn đồ thị cũng là đỉnh đơn hình.

Vì mỗi lần chia toàn bộ đồ thị thành một số thành phần liên thông để chứng minh, kích thước chắc chắn giảm đi và đều thỏa mãn tính chất, nên quy nạp đúng.

### Thứ tự loại bỏ hoàn hảo

Đặt $n=|V|$, thứ tự loại bỏ hoàn hảo $v_1,v_2,\ldots ,v_n$ là một hoán vị của $1,2,\ldots ,n$, thỏa mãn $v_i$ là đỉnh đơn hình trong đồ thị con cảm sinh của $\{v_i,v_{i+1},\ldots ,v_n\}$.

**Lemma 8**: Một đồ thị vô hướng là đồ thị dây cung khi và chỉ khi nó có một thứ tự loại bỏ hoàn hảo.

Điều kiện cần: Đồ thị dây cung có số đỉnh bằng $1$ có thứ tự loại bỏ hoàn hảo. Theo **Lemma 3** và **Lemma 7**, thứ tự loại bỏ hoàn hảo của đồ thị dây cung có $n$ đỉnh có thể thu được từ thứ tự loại bỏ hoàn hảo của đồ thị dây cung có $n-1$ đỉnh cộng thêm một đỉnh đơn hình.

Điều kiện đủ: Giả sử có một đồ thị vô hướng tồn tại chu trình có số đỉnh $>3$ và có thứ tự loại bỏ hoàn hảo. Gọi đỉnh trên chu trình xuất hiện đầu tiên trong thứ tự loại bỏ hoàn hảo là $v$, giả sử $v$ kề với $v_1,v_2$ trên chu trình, thì theo tính chất của thứ tự loại bỏ hoàn hảo tức định nghĩa đỉnh đơn hình, ta suy ra $v_1,v_2$ có cạnh nối trực tiếp với nhau, mâu thuẫn.

### Thuật toán naive { #thuật-toán-ngây-thơ }

Mỗi lần tìm một **đỉnh đơn hình** $v$, thêm vào thứ tự loại bỏ hoàn hảo.

Xóa đỉnh $v$ và các cạnh kề với nó khỏi đồ thị.

Lặp lại quá trình trên, nếu tất cả các đỉnh đều bị xóa, thì đồ thị ban đầu là đồ thị dây cung và ta đã tìm được một thứ tự loại bỏ hoàn hảo; nếu trên đồ thị không tồn tại đỉnh đơn hình nào, thì đồ thị ban đầu không phải đồ thị dây cung.

Độ phức tạp thời gian $O(n^4)$.

### Thuật toán MCS

**Thuật toán lực lượng lớn nhất** (Maximum Cardinality Search) là một phương pháp có thể tìm ra thứ tự loại bỏ hoàn hảo của đồ thị vô hướng trong độ phức tạp thời gian $O(n+m)$.

Đánh số các đỉnh theo thứ tự ngược, tức là gán nhãn cho các đỉnh theo thứ tự từ $n$ về $1$.

Đặt $label_x$ biểu thị đỉnh thứ $x$ kề với bao nhiêu đỉnh đã được gán nhãn, mỗi lần gán nhãn cho đỉnh chưa được gán nhãn có giá trị $label$ lớn nhất.

Dùng danh sách liên kết để duy trì các đỉnh $x$ thỏa mãn $label_x=i$ đối với mỗi $i$.

Vì mỗi cạnh đóng góp tối đa $2$ vào $\sum_{i=1}^n label_i$, độ phức tạp thời gian là $O(n+m)$.

**Chứng minh tính đúng đắn**:

Đặt $\alpha(x)$ là vị trí của $x$ trong thứ tự này.
Ta cần chứng minh đối với bất kỳ đồ thị dây cung nào, thứ tự do thuật toán tìm ra chắc chắn là một thứ tự loại bỏ hoàn hảo, tức là tất cả các đỉnh đứng sau một đỉnh nào đó trong thứ tự và kề với đỉnh này đều kề nhau từng đôi một.

**Lemma 9**: Xét ba đỉnh $u,v,w$ thỏa mãn $\alpha(u)<\alpha(v)<\alpha(w)$, nếu $uw$ nối với nhau, $vw$ không nối với nhau, thì $w$ chỉ đóng góp vào $label$ của $u$, không đóng góp cho $v$. Để $v$ được thêm vào thứ tự trước $u$, cần một đỉnh $x$ thỏa mãn $\alpha(v)<\alpha(x)$ và $vx$ nối với nhau, $ux$ không nối với nhau, tức là $x$ chỉ đóng góp cho $v$ mà không đóng góp cho $u$.

**Lemma 10**: Bất kỳ đồ thị dây cung nào chắc chắn không tồn tại một dãy $v_0,v_1,\dots,v_k(k\ge 2)$ thỏa mãn các tính chất sau:

1.  $v_iv_j$ nối với nhau khi và chỉ khi $|i-j|=1$.
2.  $\alpha(v_0)>\alpha(v_i)(i\in[1,k])$.
3.  Tồn tại $i\in[1,k-1]$, thỏa mãn $\alpha(v_i)<\alpha(v_{i+1})<\dots<\alpha(v_k)$ và $\alpha(v_i)<\alpha(v_{i-1})<\dots<\alpha(v_1)<\alpha(v_k)<\alpha(v_0)$.

Chứng minh:

Vì $\alpha(v_1)<\alpha(v_k)<\alpha(v_0)$, và $v_1v_0$ nối với nhau, $v_kv_0$ không nối với nhau, nên theo Lemma 9, tồn tại $x$ thỏa mãn $\alpha(v_k)<\alpha(x)$ và $v_kx$ nối với nhau, $v_1x$ không nối với nhau.

Xét $j\in(1,k]$ nhỏ nhất thỏa mãn $v_jx$ nối với nhau, ta có thể suy ra $v_0x$ không nối với nhau, nếu không $v_0v_1\cdots v_jx$ tạo thành một chu trình có độ dài $\ge 4$ và không có dây cung.

Nếu $x<v_0$, thì $v_0,v_1,\dots,v_j,x$ cũng là một dãy thỏa mãn tính chất; nếu $v_0<x$ thì $x,v_j,\dots,v_1,v_0$ cũng là một dãy thỏa mãn tính chất.

Trong suy luận trên, ta đã làm tăng $\min(v_0,v_k)$, do đó nếu tiếp tục suy luận mãi, chắc chắn sẽ dẫn đến mâu thuẫn.

**Theorem 1**: Đối với bất kỳ đồ thị dây cung nào, thứ tự do thuật toán lực lượng lớn nhất tìm ra chắc chắn là một thứ tự loại bỏ hoàn hảo.

Chứng minh: Xét ba đỉnh bất kỳ $u,v,w$ thỏa mãn $\alpha(u)<\alpha(v)<\alpha(w)$, ta cần chứng minh nếu $uv$ nối với nhau, $uw$ nối với nhau, thì $vw$ chắc chắn nối với nhau.

Xét phương pháp phản chứng, giả sử không nối với nhau, thì $w,u,v$ chính là một dãy thỏa mãn các tính chất trong **Lemma 10**. Ta đã chứng minh dãy như vậy không tồn tại, nên mâu thuẫn, suy ra $vw$ nối với nhau.

???+ note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/graph/code/chord/chord_1.cpp:var"
    --8<-- "docs/graph/code/chord/chord_1.cpp:mcs"
    ```

Nếu đồ thị ban đầu là đồ thị dây cung, kết quả tìm được lúc này chính là thứ tự loại bỏ hoàn hảo; nhưng vì đồ thị ban đầu có thể không phải là đồ thị dây cung, nên kết quả tìm được lúc này chắc chắn không phải là thứ tự loại bỏ hoàn hảo, do đó bài toán quy về **kiểm tra xem thứ tự tìm được có phải là thứ tự loại bỏ hoàn hảo của đồ thị ban đầu hay không**.

### Kiểm tra một thứ tự có phải là thứ tự loại bỏ hoàn hảo hay không

#### Thuật toán naive { #thuật-toán-ngây-thơ\_1 }

Theo định nghĩa, lần lượt kiểm tra xem các đỉnh kề với $v_i$ trong $\{v_i,v_{i+1},\ldots ,v_n\}$ trên thứ tự loại bỏ hoàn hảo $v$ có tạo thành một clique hay không. Độ phức tạp thời gian $O(nm)$.

#### Thuật toán sau khi tối ưu

Đặt $N^+(u)$ là tập các đỉnh nằm sau $u$ trong thứ tự và kề với $u$, $f(u)$ là đỉnh đứng đầu tiên trong thứ tự thuộc tập đó. Với mỗi đỉnh $u$ có $N^+(u)$ khác rỗng, chỉ cần kiểm tra xem mọi đỉnh trong $N^+(u)\setminus\{f(u)\}$ có đều kề với $f(u)$ hay không.

Điều kiện này hiển nhiên là điều kiện cần. Điều kiện đủ có thể quy nạp từ cuối thứ tự về đầu: nếu các đỉnh phía sau đều thỏa mãn yêu cầu của thứ tự loại bỏ hoàn hảo, thì $N^+(f(u))$ là một clique. Khi kiểm tra đạt, $N^+(u)\setminus\{f(u)\}\subseteq N^+(f(u))$, và các đỉnh trong đó đều kề với $f(u)$, nên $N^+(u)$ cũng là một clique. Khi $N^+(u)$ rỗng thì không cần kiểm tra.

Trước tiên duyệt danh sách kề để tìm $f(u)$ của mỗi đỉnh, và gom các đỉnh có cùng $f(u)$ thành một nhóm. Khi xử lý nhóm có $f(u)=v$, trước tiên đánh dấu tất cả các đỉnh kề của $v$, sau đó duyệt danh sách kề của từng đỉnh $u$ trong nhóm, kiểm tra xem các đỉnh kề nằm sau $v$ trong thứ tự có đều được đánh dấu hay không. Dùng chính chỉ số đỉnh $v$ làm giá trị đánh dấu thì không cần phải xóa mảng đánh dấu sau mỗi nhóm kiểm tra. Mỗi đỉnh thuộc tối đa một nhóm, danh sách kề của mỗi đỉnh được duyệt tối đa một lần khi tìm $f(u)$, khi đặt đánh dấu và khi kiểm tra, do đó tổng độ phức tạp thời gian là $O(n+m)$.

???+ note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/graph/code/chord/chord_1.cpp:var"
    --8<-- "docs/graph/code/chord/chord_1.cpp:core"
    ```

Đến đây, **bài toán kiểm tra đồ thị dây cung** có thể được giải quyết trong độ phức tạp thời gian $O(n+m)$.

## Clique cực đại của đồ thị dây cung

Đặt $N(x)$ là tập các đỉnh thỏa mãn có cạnh nối trực tiếp với $x$ và đứng sau $x$ trên thứ tự loại bỏ hoàn hảo. Khi đó clique cực đại của đồ thị dây cung chắc chắn có dạng $\{x\}+N(x)$.

Chứng minh: Xét một clique cực đại $V$ của đồ thị dây cung, gọi $x$ là đỉnh xuất hiện đầu tiên trong thứ tự loại bỏ hoàn hảo trong số các đỉnh của $V$, chắc chắn có $V\subseteq \{x\}+N(x)$, lại vì $V$ là clique cực đại, nên $V=\{x\}+N(x)$.

Đồ thị dây cung có tối đa $n$ clique cực đại. Để tìm tất cả các clique cực đại của đồ thị dây cung, có thể kiểm tra xem mỗi $\{x\}+N(x)$ có phải là clique cực đại hay không.

Đặt $A=\{x\}+N(x),B=\{y\}+N(y)$, nếu $A\subsetneqq B$, thì $A$ không phải là clique cực đại. Lúc này trên thứ tự loại bỏ hoàn hảo hiển nhiên $y$ đứng trước $x$.

Đặt $nxt_x$ biểu thị đỉnh đứng đầu tiên trong $N(x)$ trên thứ tự loại bỏ hoàn hảo, $y*$ biểu thị đỉnh đứng sau cùng trong tất cả các $y$ thỏa mãn $A\subseteq B$. Lúc này tất yếu phải có $nxt_{y*}=x$, nếu không $y*$ chưa phải là đỉnh đứng sau cùng, gán $y*=nxt_{y*}$ vẫn thỏa mãn điều kiện.

$A\subsetneqq B$ khi và chỉ khi $|A|+1\le |B|$.

Bài toán quy về kiểm tra xem có tồn tại $y$ thỏa mãn $nxt_y=x$ và $|N(x)|+1\le |N(y)|$ hay không. Độ phức tạp thời gian $O(n+m)$.

```cpp
for (int i = 1; i <= n; i++) {
  cur = 0;
  for (vector<int>::iterator it = G[p[i]].begin(); it != G[p[i]].end(); it++)
    if (rnk[p[i]] < rnk[*it]) {
      s[++cur] = *it;
      if (rnk[s[cur]] < rnk[s[1]]) swap(s[1], s[cur]);
    }
  fst[p[i]] = s[1];
  N[p[i]] = cur;
}
for (int i = 1; i <= n; i++) {
  if (!vis[p[i]]) ans++;
  if (N[p[i]] >= N[fst[p[i]]] + 1) vis[fst[p[i]]] = true;
}
```

## Sắc số / Chỉ số clique của đồ thị dây cung

Một cách xây dựng: Lần lượt tô màu từng đỉnh theo thứ tự loại bỏ hoàn hảo từ sau ra trước, tô cho mỗi đỉnh màu nhỏ nhất có thể tô được. Độ phức tạp thời gian $O(m+n)$.

Chứng minh tính đúng đắn: Giả sử phương pháp trên sử dụng $t$ màu, thì $t\ge \chi(G)$. Vì mỗi đỉnh trên một clique đều có màu khác nhau, nên $t=\omega(G)$, theo **Lemma 1**, $t=\omega(G)\le \chi(G)$. Tổng hợp lại, ta có $t=\chi(G)=\omega(G)$.

Nếu không cần phương án tô màu, chỉ cần tìm sắc số / chỉ số clique của đồ thị dây cung, có thể lấy giá trị lớn nhất của $|\{x\}+N(x)|$.

```cpp
for (int i = 1; i <= n; i++) ans = max(ans, deg[i] + 1);
```

## Tập độc lập lớn nhất / Phủ clique tối thiểu của đồ thị dây cung

Tập độc lập lớn nhất: Duyệt thứ tự loại bỏ hoàn hảo từ trước ra sau, chọn tất cả các đỉnh không có cạnh nối trực tiếp với bất kỳ đỉnh nào đã được chọn.

Phủ clique tối thiểu: Giả sử tập độc lập lớn nhất là $\{v_1,v_2,\ldots ,v_t\}$, khi đó tập hợp các clique $\{\{v_1+N(v_1)\},\{v_2+N(v_2)\},\ldots ,\{v_t+N(v_t)\} \}$ là một phủ clique tối thiểu của đồ thị. Độ phức tạp thời gian đều là $O(n+m)$.

Chứng minh tính đúng đắn: Giả sử kích thước tập độc lập và số lượng clique phủ của phương án trên là $t$, theo định nghĩa ta có $t\le \alpha(G),t\ge \kappa(G)$, theo **Lemma 2**, $\alpha(G)\le \kappa(G)$, nên $t=\alpha(G)=\kappa(G)$.

```cpp
for (int i = 1; i <= n; i++)
  if (!vis[p[i]]) {
    ans++;
    for (vector<int>::iterator it = G[p[i]].begin(); it != G[p[i]].end(); it++)
      vis[*it] = true;
  }
```

## Bài tập

[Library Checker - Chordal Graph Recognition](https://judge.yosupo.jp/problem/chordal_graph_recognition)

[SPOJ FISHNET - Fishing Net](https://www.spoj.com/problems/FISHNET)

[P3196\[HNOI2008\] 神奇的国度](https://www.luogu.com.cn/problem/P3196)

[P3852\[TJOI2007\] 小朋友](https://www.luogu.com.cn/problem/P3852)

## Tài liệu tham khảo

[弦图相关](https://yhx-12243.github.io/OI-transit/memos/15.html)

[2009 WC 讲稿](https://github.com/hzwer/shareOI/blob/master/%E5%9B%BE%E8%AE%BA/%E5%BC%A6%E5%9B%BE%E4%B8%8E%E5%8C%BA%E9%97%B4%E5%9B%BE_%E9%99%88%E4%B8%B9%E7%90%A6.pptx)

[弦图总结 - 租酥雨](https://www.cnblogs.com/zhoushuyu/p/8716935.html)

[R. E. Tarjan and M. Yannakakis, Simple linear-time algorithms to test chordality of graphs,test acyclicity of hypergraphs,and selectively reduce acyclic hypergraphs, SIAM J. Comput., 13 (1984), pp. 566–579.](https://dl.acm.org/doi/abs/10.1137/0213035)
