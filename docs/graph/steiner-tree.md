Bài toán cây Steiner là một bài toán tối ưu tổ hợp, tương tự như cây khung nhỏ nhất (MST), thuộc loại mạng ngắn nhất. Cây khung nhỏ nhất tìm mạng ngắn nhất trên tập đỉnh và tập cạnh cho trước sao cho tất cả các đỉnh liên thông. Trong khi đó, cây Steiner nhỏ nhất cho phép thêm các đỉnh phụ bên ngoài tập đỉnh cho trước để tổng chi phí của mạng ngắn nhất tạo thành là nhỏ nhất.

## Giới thiệu bài toán

Vào đầu thế kỷ 19, Steiner, một học giả hình học nổi tiếng tại Đại học Berlin, đã nghiên cứu một bài toán rất đơn giản nhưng giàu tính gợi mở: nối ba ngôi làng bằng hệ thống đường có tổng chiều dài nhỏ nhất. Nói theo ngôn ngữ toán học, cho ba điểm $A$, $B$, $C$ trên mặt phẳng, hãy tìm điểm thứ tư $P$ trên mặt phẳng sao cho tổng $a+b+c$ là nhỏ nhất, với $a$, $b$, $c$ lần lượt là khoảng cách từ $P$ đến $A$, $B$, $C$.

Đáp án của bài toán là: nếu mọi góc trong của tam giác $\textit{ABC}$ đều nhỏ hơn $120^{\circ}$, thì $P$ là điểm mà các cạnh $\textit{AB}$, $\textit{BC}$, $\textit{AC}$ cùng nhìn dưới góc $120^{\circ}$. Nếu tam giác $\textit{ABC}$ có một góc, chẳng hạn góc $C$, lớn hơn hoặc bằng $120^{\circ}$, thì điểm $P$ trùng với đỉnh $C$.

### Mở rộng bài toán

1.  Trong bài toán Steiner, ta được cho ba điểm cố định $A,B,C$. Một cách tự nhiên, ta có thể mở rộng bài toán này sang trường hợp cho $n$ điểm $A_1,A_2,\dots,A_n$; ta cần tìm điểm $P$ trên mặt phẳng sao cho tổng khoảng cách $a_1+a_2+\dots+a_n$ là nhỏ nhất, trong đó $a_i$ là khoảng cách $PA_i$.

2.  Khi xét thêm các yếu tố liên quan khác của các điểm, ta đưa vào trọng số. Các yếu tố liên quan của $n$ điểm có thể quy đổi thành trọng số, và ta cần tìm điểm $P$ trên mặt phẳng sao cho tổng tích của khoảng cách và trọng số $a_1\cdot w_1+a_2\cdot w_2+\dots+a_n\cdot w_n$ là nhỏ nhất, trong đó $w_i$ là trọng số của mỗi điểm.

3.  R. Courant và H. Robbins cho rằng cách mở rộng đầu tiên chỉ mang tính hời hợt. Để thu được một mở rộng thực sự có giá trị cho bài toán Steiner, cần từ bỏ việc tìm một điểm $P$ đơn lẻ mà thay bằng một «mạng đường» có tổng độ dài ngắn nhất. Phát biểu bằng toán học: cho $n$ điểm $A_1,A_2,\cdots,A_n$, hãy tìm một hệ thống các đoạn thẳng nối $n$ điểm này có tổng độ dài nhỏ nhất, sao cho hai điểm bất kỳ đều có thể nối với nhau bởi đường gấp khúc tạo thành từ các đoạn thẳng trong hệ thống. Họ gọi bài toán mới này là **bài toán cây Steiner**. Trong trường hợp cho $n$ điểm, sẽ có tối đa $n-2$ điểm nối thêm (điểm Steiner). Tại mỗi điểm Steiner, có tối đa ba cạnh đi qua. Nếu có ba cạnh, chúng đôi một tạo với nhau góc $120^{\circ}$; nếu có hai cạnh, điểm Steiner này bắt buộc phải là một trong các điểm đã cho và góc tạo bởi hai cạnh đó phải lớn hơn hoặc bằng $120^{\circ}$.

Mạng ngắn nhất nối nhiều hơn ba điểm:

![steiner-tree1](./images/steiner-tree-1.svg)

Trong trường hợp thứ nhất, nghiệm gồm năm đoạn thẳng với hai điểm Steiner (màu đỏ $s_1,s_2$), tại đó ba đoạn thẳng giao nhau và tạo với nhau góc $120^{\circ}$. Nghiệm của trường hợp thứ hai chứa ba điểm Steiner. Trong trường hợp thứ ba, một hoặc vài điểm Steiner có thể bị suy biến, hoặc được thay thế bởi một hoặc vài điểm đã cho.

Ta biểu diễn mô hình bài toán cây Steiner dưới dạng lý thuyết đồ thị.

![steiner-tree2](./images/steiner-tree-2.svg)

Đối với dạng thứ nhất, nếu chọn tập điểm then chốt là $\{1,2,3,4\}$, tổng trọng số cạnh nhỏ nhất khi nối trực tiếp bốn điểm then chốt này là 12. Nếu sử dụng thêm đỉnh số 5, tổng trọng số cạnh nhỏ nhất là 9, cho kết quả tối ưu hơn.

Đối với dạng thứ hai, nếu chọn tập điểm then chốt là $\{1,2,3,4\}$, một số điểm trong bốn điểm then chốt này thậm chí không có cạnh nối trực tiếp với nhau, nên bắt buộc phải cân nhắc sử dụng điểm nối thêm (điểm Steiner). Khi thêm đỉnh số 5, ta thu được tổng trọng số cạnh nhỏ nhất là 9.

Đồng thời ta cũng có thể thấy trong cả hai hình, các điểm Steiner ứng với đỉnh 1 và đỉnh 4 bị suy biến và được thay thế bởi chính đỉnh 1 hoặc đỉnh 4.

## Bài tập ví dụ

Trước tiên, hãy cùng làm quen với bài toán cây Steiner nhỏ nhất qua một bài tập mẫu. Xem [【Mẫu】Cây Steiner nhỏ nhất](https://www.luogu.com.cn/problem/P6192).

Đề bài đã rất rõ ràng: cho đồ thị liên thông $G$ gồm $n$ đỉnh và $k$ điểm then chốt, hãy kết nối $k$ điểm then chốt sao cho tổng trọng số các cạnh của cây khung tạo thành là nhỏ nhất.

Kết hợp với kiến thức ở trên, ta biết rằng tổng trọng số khi nối trực tiếp $k$ điểm then chốt này chưa chắc đã là nhỏ nhất, hoặc $k$ điểm then chốt này không nhất thiết nối trực tiếp (kề nhau). Do đó, ta nên sử dụng cả $n-k$ đỉnh còn lại.

Ta sử dụng quy hoạch động trạng thái (Bitmask DP) để giải. Gọi $f(i,S)$ là tổng trọng số cạnh nhỏ nhất của một cây có gốc tại $i$ và chứa tất cả các đỉnh trong tập $S$.

Xét phép chuyển trạng thái:

-   Trước tiên xử lý chuyển trạng thái từ các tập con liên thông: $f(i,S)\leftarrow \min(f(i,S),f(i,T)+f(i,S-T))$.

-   Nới lỏng cạnh trong trạng thái liên thông của tập con hiện tại: $f(i,S)\leftarrow \min(f(i,S),f(j,S)+w(j,i))$. Trong đoạn mã bên dưới, dùng một mảng `tree[tot]` để lưu thông tin liên quan đến hai đỉnh $i,j$ được nối với nhau.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/graph/code/steiner-tree/steiner-tree_1.cpp"
    ```

Một bài tập ví dụ kinh điển khác là [\[WC2008\] Kế hoạch tham quan](https://www.luogu.com.cn/problem/P4294).

Bài toán này yêu cầu tìm cây Steiner có tổng trọng số đỉnh nhỏ nhất. Gọi $f(i,S)$ là tổng trọng số đỉnh nhỏ nhất của một cây có gốc tại $i$ và chứa tất cả các đỉnh trong tập $S$, với $a_i$ là trọng số của đỉnh $i$.

Xét phép chuyển trạng thái:

-   $f(i,S)\leftarrow \min(f(i,S),f(i,T)+f(i,S-T)-a_i)$. Do khi gộp tại đây, cùng một trọng số đỉnh $a_i$ bị cộng hai lần nên phải trừ đi một lần.

-   $f(i,S)\leftarrow \min(f(i,S),f(j,S)+a_i)$.

Phép chuyển trạng thái tương tự bài mẫu ở trên, nhưng để in ra đáp án, ta cần lưu lại đường đi trong quá trình quy hoạch động.

Dùng `pre[i][s]` để lưu thông tin về đỉnh và tập hợp khi chuyển đến trạng thái có gốc tại $i$ và tập trạng thái liên thông là $s$. Sau khi quy hoạch động kết thúc, xuất phát từ `pre[root][S]`, ta tìm các đỉnh nối với các đỉnh trong tập hợp và tách dần tập $S$, dùng mảng `ans` để ghi lại các đỉnh đã sử dụng; khi tập hợp được tách xong thì quá trình tìm kiếm cũng kết thúc.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/graph/code/steiner-tree/steiner-tree_2.cpp"
    ```

## Bài tập luyện tập

-   [【Mẫu】Cây Steiner nhỏ nhất](https://www.luogu.com.cn/problem/P6192)
-   [\[WC2008\] Kế hoạch tham quan](https://www.luogu.com.cn/problem/P4294)
-   [\[JLOI2015\] Kết nối đường ống](https://loj.ac/problem/2110)
-   [\[APIO2013\] Robot](https://www.luogu.com.cn/problem/P3638)
