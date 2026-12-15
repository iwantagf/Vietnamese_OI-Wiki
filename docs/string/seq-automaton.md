Trước khi đọc bài viết này, vui lòng đọc trước bài [Automaton](../misc/fsm.md).

## Định nghĩa

Sequence Automaton là một automaton chấp nhận và chỉ chấp nhận các dãy con (subsequence) của một string.

Trong bài viết này, ta dùng $s$ để chỉ string đó.

### Trạng thái

Nếu $s$ chứa $n$ ký tự, thì Sequence Automaton gồm $n+1$ trạng thái.

Gọi $t$ là một dãy con của $s$, khi đó $\delta(start, t)$ là vị trí cuối cùng của $t$ trong lần xuất hiện đầu tiên của nó trong $s$.

Nói cách khác, một trạng thái $i$ biểu diễn hiệu giữa tập các dãy con của tiền tố $s[1..i]$ và tập các dãy con của tiền tố $s[1..i-1]$.

Tất cả các trạng thái trên Sequence Automaton đều là trạng thái chấp nhận.

### Chuyển trạng thái

Từ định nghĩa trạng thái ta có thể suy ra $\delta(u, c)=\min\{i|i>u,s[i]=c\}$, tức là vị trí xuất hiện tiếp theo của ký tự $c$.

Tại sao lại là vị trí xuất hiện «tiếp theo»? Bởi vì nếu $i>j$, tập các dãy con của hậu tố $s[i..|s|]$ là tập con của tập các dãy con của hậu tố $s[j..|s|]$, nên việc chọn vị trí càng gần phía trước càng tối ưu.

## Cài đặt

Duyệt từ sau ra trước, trong quá trình đó duy trì vị trí xuất hiện đầu tiên (gần nhất về phía trước) của mỗi ký tự:

$$
\begin{array}{ll}
1 & \textbf{Input. } \text{A string } S\\
2 & \textbf{Output. } \text{The state transition of the sequence automaton of }S \\
3 & \textbf{Method. }  \\
4 & \textbf{for }c\in\Sigma\\
5 & \qquad next[c]\gets null\\
6 & \textbf{for }i\gets|S|\textbf{ downto }1\\
7 & \qquad next[S[i]]\gets i\\
8 & \qquad \textbf{for }c\in\Sigma\\
9 & \qquad\qquad \delta(i-1,c)\gets next[c]\\
10 & \textbf{return }\delta
\end{array}
$$

Độ phức tạp để xây dựng theo cách này là $O(n|\Sigma|)$.

## Bài tập ví dụ

???+ example "[「HEOI2015」Substring không chung ngắn nhất](https://loj.ac/problem/2123)"
    Cho hai string $A$ và $B$ gồm các chữ cái tiếng Anh viết thường ($1\le |A|, |B|\le 2000$), hãy tìm:
    
    1.  Một substring ngắn nhất của $A$ mà không phải là substring của $B$;
    2.  Một substring ngắn nhất của $A$ mà không phải là dãy con của $B$;
    3.  Một dãy con ngắn nhất của $A$ mà không phải là substring của $B$;
    4.  Một dãy con ngắn nhất của $A$ mà không phải là dãy con của $B$.

??? note "Lời giải"
    Hai yêu cầu 1 và 3 của bài toán cần sử dụng Suffix Automaton, và cách làm tương tự nhau, ở đây chỉ trình bày lời giải cho hai yêu cầu 2 và 4.
    
    Yêu cầu thứ 2 khá đơn giản: duyệt các substring của $A$ rồi đưa vào Sequence Automaton của $B$, nếu không được chấp nhận thì cập nhật vào đáp án.
    
    Yêu cầu thứ 4 cần dùng quy hoạch động (DP). Gọi $f(i, j)$ là số ký tự tối thiểu cần thêm vào khi đang ở trạng thái $i$ trong Sequence Automaton của $A$ và trạng thái $j$ trong Sequence Automaton của $B$ để tạo thành một dãy không phải là dãy con chung. Công thức chuyển trạng thái là:
    
    $$
    f(i, j)=\min_{\delta_A(i,c)\ne \textit{null}}f(\delta_A(i, c), \delta_B(j, c))+1.
    $$
    
    Trạng thái cơ sở là $f(i, \textit{null})=0$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/seq-automaton/seq-automaton_1.cpp"
    ```
