author: Ir1d, partychicken, ouuan, Marcythm, TianyiQ

## Tổng quan

Kiến thức tiên quyết: [Hàm ngẫu nhiên](../misc/random.md) và [Khái niệm xác suất cơ bản](../math/probability/basic-conception.md)

Bài viết này sẽ phân loại sơ bộ các kỹ thuật liên quan đến ngẫu nhiên hóa trong OI/ICPC và giới thiệu từng loại. Bài viết cũng sẽ giới thiệu một số phương pháp ít được sử dụng trong OI/ICPC, nhưng có phong cách khá gần gũi với OI/ICPC; những nội dung này sẽ được đánh dấu bằng `(*)` ở phía trước.

Cách phân loại này không đại diện cho sự đồng thuận rộng rãi và chắc chắn không thể bao quát hết mọi khả năng, do đó chỉ mang tính chất tham khảo.

**Ký hiệu và quy ước**:

-   $\mathrm{Pr}[A]$ biểu thị xác suất xảy ra biến cố $A$.
-   $\mathrm{E}[X]$ biểu thị kỳ vọng của biến ngẫu nhiên $X$.
-   Dấu gán $:=$ biểu thị việc đưa vào một đại lượng mới, ví dụ $Y:=1926$ nghĩa là đưa vào đại lượng $Y$ có giá trị $1926$.

## Dùng tập hợp ngẫu nhiên phủ phần tử mục tiêu

Trong không gian nghiệm khổng lồ có một (hoặc nhiều) nghiệm mà chúng ta mong muốn. Chúng ta có thể thử tung lưới nhiều lần, chỉ cần có một lần bắt trúng nghiệm mục tiêu là sẽ thành công.

### Ví dụ: Kiểm tra đồ thị ba phía

???+ note "Bài toán"
    Cho một đơn đồ thị vô hướng gồm $n$ đỉnh và $m$ cạnh, hãy tô màu mỗi đỉnh bằng ba màu RGB sao cho hai đỉnh kề nhau bất kỳ luôn khác màu, hoặc báo vô nghiệm.

Với mỗi đỉnh $v$, chọn ngẫu nhiên độc lập với xác suất đều một màu $C_v$ từ $\{R,G,B\}$, và ép buộc rằng $v$ **không** được tô màu $C_v$. Xác suất để nghiệm tối ưu thỏa mãn đúng các ràng buộc này hiển nhiên là $\big(\frac 23\big)^n$.

Dưới các ràng buộc này, đối với một cặp đỉnh kề nhau $(u,v)$, yêu cầu "$u,v$ khác màu" tương đương với quan hệ "kéo theo" sau đây:

-   Với mọi màu $X$ khác $C_u,C_v$, nếu $u$ được tô màu $X$, thì $v$ phải được tô màu $\{R,G,B\}\setminus\{X,C_v\}$.

Do đó, ta có thể đặt một biến boolean $B_v$ cho mỗi đỉnh $v$, giá trị của nó biểu thị $v$ được tô màu nào trong hai màu còn lại. Nhờ mô hình 2-SAT, ta có thể giải quyết bài toán này với độ phức tạp $O(n+m)$.

Làm như vậy, xác suất đúng trong một lần chạy là $\big(\frac 23\big)^n$. Lặp lại thuật toán $-\big(\frac 32\big)^n\log \epsilon$ lần, chỉ cần có một lần tìm được nghiệm thì xuất ra, như vậy có thể đảm bảo xác suất đúng là $1-\epsilon$. (Xem chi tiết ở phần "Phân tích cận trên xác suất" phía sau).

***

**Nhìn lại**: Trong bài toán này, "không gian nghiệm" chính là tập $\{R,G,B\}^n$, mỗi lần chúng ta áp đặt các ràng buộc ngẫu nhiên để tìm kiếm "nghiệm mục tiêu" — tức cách tô màu hợp lệ — trong một phạm vi đã được thu hẹp.

### Ví dụ: [CodeChef SELEDGE](https://www.codechef.com/problems/SELEDGE)

???+ note "Tóm tắt đề bài"
    Cho một đồ thị vô hướng có trọng số không âm trên cả đỉnh và cạnh, hãy tìm một tập cạnh $S$ có kích thước $\leq K$ sao cho tổng trọng số các đỉnh kề với $S$ trừ đi tổng trọng số các cạnh trong $S$ là lớn nhất. Trọng số của một đỉnh chỉ được tính một lần.

Nhận xét: Nếu trong các cạnh được chọn có ba cạnh tạo thành một đường đi đơn (xích), thì việc xóa cạnh ở giữa chắc chắn không tệ hơn; nếu trong các cạnh được chọn có một số cạnh tạo thành chu trình, thì việc xóa bất kỳ cạnh nào trong đó chắc chắn không tệ hơn.

Hệ quả: Tập cạnh được chọn trong nghiệm tối ưu chắc chắn tạo thành một số đồ thị hình sao rời nhau (tức các cây có đường kính không vượt quá 2).

Hệ quả: Tập cạnh được chọn trong nghiệm tối ưu chắc chắn tạo thành một đồ thị hai phía.

Chúng ta tô ngẫu nhiên độc lập với xác suất đều mỗi đỉnh bằng một trong hai màu đen hoặc trắng, và yêu cầu cách tô màu này cũng chính là cách tô màu đen trắng của đồ thị hai phía tương ứng với nghiệm tối ưu.

Thử tính xác suất để nghiệm tối ưu thỏa mãn yêu cầu này:

-   Xét một đồ thị hình sao có $n$ đỉnh, hiển nhiên nó có 2 cách tô màu, nên xác suất nó được tô đúng màu là $\dfrac 2{2^n}=2^{1-n}$.
-   Giả sử số đỉnh của mỗi hình sao trong nghiệm tối ưu lần lượt là $a_1,\cdots,a_l$, thì chắc chắn có $(a_1-1)+\cdots+(a_l-1)\leq K$, trong đó $K$ là số cạnh tối đa có thể chọn.
-   Từ đó xác suất để tất cả các hình sao đều được tô đúng màu là $2^{1-a_1}\cdots 2^{1-a_l}\geq 2^{-K}$.

Dưới yêu cầu trên, thử xây dựng mô hình luồng cực đại chi phí cực tiểu (MCMF) để tính đáp án tối ưu:

-   Xây dựng đồ thị hai phía, các đỉnh trắng ở bên trái và nối với $S$, các đỉnh đen ở bên phải và nối với $T$.
    -   Với đỉnh trắng $v$, nối từ $S$ đến nó một cạnh có dung lượng 1, chi phí $-A_v$, và một cạnh có dung lượng $\infty$, chi phí 0.
    -   Với đỉnh đen $v$, nối từ nó đến $T$ một cạnh có dung lượng 1, chi phí $-A_v$, và một cạnh có dung lượng $\infty$, chi phí 0.
-   Với mỗi cạnh $(u,v,B)$ trong đồ thị ban đầu thỏa mãn $u$ màu trắng, $v$ màu đen, nối một cạnh từ $u$ đến $v$ có dung lượng 1, chi phí $B$.
-   Giới hạn tổng luồng trong đồ thị này không vượt quá $K$, khi đó số đối của chi phí cực tiểu chính là đáp án.

Khi giải bài toán luồng chi phí bằng SPFA, độ phức tạp là $O\big(K^2(n+m)\big)$, chứng minh:

-   Trước hết, hiển nhiên số lần chạy SPFA $\leq K$.
-   Tiếp theo, trong một lần chạy SPFA, bất kỳ đỉnh nào cũng được đưa vào hàng đợi tối đa $O(K)$ lần. Lý do là:
    -   Tại mọi thời điểm, số cạnh có luồng đi qua không vượt quá $3K$, nếu không điều đó có nghĩa là đã chọn hơn $K$ cạnh trong đồ thị ban đầu.
    -   Đối với bất kỳ đường tăng luồng nào có độ dài $L$, trong đó có ít nhất $\dfrac L2-2$ cạnh là cạnh ngược của một cạnh nào đó đang có luồng, bởi vì các cạnh thuận đều hướng từ bên trái sang bên phải đồ thị, chỉ có các cạnh ngược này mới hướng từ bên phải sang bên trái.
    -   Tổng hợp hai điều trên, độ dài của bất kỳ đường tăng luồng nào không vượt quá $6K+4$.
-   Tóm lại, độ phức tạp là $O\big(K^2(n+m)\big)$.

Tương tự bài trước, ta cần lặp lại toàn bộ quá trình $-2^K \log\epsilon$ lần để đạt được xác suất đúng $1-\epsilon$. Tổng độ phức tạp là $O\big(2^KK^2(n+m)\cdot -\log\epsilon\big)$.

## Dùng phần tử ngẫu nhiên bắn trúng tập mục tiêu

Chúng ta cần xác định một phần tử bất kỳ trong một tập hợp, vì vậy ta chọn ngẫu nhiên các phần tử với hy vọng có thể bắn trúng tập hợp này.

### Ví dụ: [Gym 101550I](https://codeforces.com/gym/101550/attachments)

???+ note "Tóm tắt đề bài"
    Cho một đồ thị có dạng: hai đường đi (xích) song song, cộng thêm hai cạnh song song nối hai đầu mút tương ứng của hai đường đi đó. Cho một số đường đi đơn trên đồ thị này (mỗi đường đi biểu thị một cuộc gọi), hãy chọn ít cạnh nhất có thể để đặt thiết bị nghe lén, sao cho trên mỗi đường đi đã cho đều có ít nhất một thiết bị nghe lén.

Toàn bộ đồ thị có thể tách thành một chu trình cộng thêm bốn nhánh (xích) vươn ra từ chu trình. Với bất kỳ nhánh nào trong bốn nhánh này (ký hiệu là $C$), xét cách đặt thiết bị nghe lén trên nhánh này, ta dễ dàng thu được phương án thỏa mãn các điều kiện sau bằng thuật toán tham lam:

-   Với tiền đề chặn được tất cả các cuộc gọi diễn ra hoàn toàn bên trong $C$, số lượng thiết bị nghe lén sử dụng là ít nhất.
-   Với tiền đề ở ý trên, làm cho khoảng cách ngắn nhất từ thiết bị nghe lén trên $C$ đến chu trình là nhỏ nhất có thể.
    -   Mục đích của yêu cầu này là để chặn được nhiều nhất có thể các cuộc gọi có đúng một đầu mút nằm bên trong $C$.

Tiếp theo xét tổng cộng 4 cạnh tại chỗ nối giữa các nhánh và chu trình, ta duyệt vét cạn xem trên các cạnh này có đặt thiết bị nghe lén hay không. Hiển nhiên, nếu muốn chặn các cuộc gọi đi xuyên qua cả nhánh và chu trình, việc đặt thiết bị trên 4 cạnh này chắc chắn là tối ưu. Bây giờ, ta có thể phân loại các đường dây cuộc gọi thành các loại sau:

1.  Đường dây cuộc gọi nằm hoàn toàn trên nhánh. Các đường dây này chắc chắn đã bị chặn, nên có thể bỏ qua.
2.  Đường dây cuộc gọi đi xuyên qua nhánh và chu trình, và đã bị chặn. Chúng có thể bỏ qua.
3.  Đường dây cuộc gọi đi xuyên qua nhánh và chu trình, nhưng chưa bị chặn. Ta có thể cắt bỏ trực tiếp phần nằm trên nhánh của nó (vì phương án đặt thiết bị trên nhánh đã cố định), chỉ giữ lại phần nằm trên chu trình.
4.  Đường dây cuộc gọi nằm hoàn toàn trên chu trình.

Đến đây, bài toán được chuyển về bài toán trên chu trình.

Giả sử trong nghiệm tối ưu, thiết bị nghe lén được đặt trên tập cạnh $S$ của chu trình; nếu ta đã xác định được bất kỳ phần tử $e$ nào trong $S$, ta có thể:

-   Trước tiên cắt chu trình tại $e$ để biến thành một đường thẳng (xích).
-   Sau đó bắt đầu tham lam từ $e$, liên tục tìm cạnh đặt thiết bị nghe lén tiếp theo. Lưu ý rằng nếu tiền xử lý phù hợp, mỗi bước tham lam có thể thực hiện trong độ phức tạp $O(1)$.
-   Từ đó giải quyết bài toán với độ phức tạp $O(|S|)$.

Ta nghĩ đến việc chọn ngẫu nhiên một cạnh $e'$ trên chu trình, ép buộc $e'\in S$ rồi thực hiện quá trình trên, lặp lại nhiều lần và lấy phương án tối ưu nhất.

Phân tích độ phức tạp một lần chạy:

-   Nhận xét: Gọi $S'$ là nghiệm tối ưu trong số tất cả các phương án có chọn $e'$, thì $|S'|\leq |S|+1$.
-   Từ đó độ phức tạp một lần chạy là $O(|S'|)=O(|S|)$.

Phân tích xác suất đúng:

-   Hiển nhiên xác suất đúng một lần là $\dfrac {|S|}n$, trong đó $n$ là độ dài chu trình.
-   Do đó cần lặp lại $-\dfrac n{|S|}\log\epsilon$ lần để đạt xác suất đúng $1-\epsilon$.

Tóm lại, độ phức tạp của thuật toán là $O\big(|S|\cdot -\dfrac n{|S|}\log\epsilon\big)=O(-n\log\epsilon)$.

### Ví dụ: [CSES 1685 New Flight Routes](https://cses.fi/problemset/task/1685)

???+ note "Tóm tắt đề bài"
    Cho một đồ thị có hướng, hãy thêm ít cạnh nhất có thể để đồ thị trở nên liên thông mạnh, cần **in ra phương án**.

Trước tiên nén các thành phần liên thông mạnh (SCC) của đồ thị ban đầu. Mục tiêu của chúng ta hiển nhiên là làm cho mọi đỉnh thu (sink - bậc ra bằng 0) có thể đi tới mọi đỉnh nguồn (source - bậc vào bằng 0).

Không khó để chứng minh rằng ta chắc chắn chỉ nối cạnh từ đỉnh thu đến đỉnh nguồn, bởi vì bất kỳ cạnh nối nào khác đều có thể tương ứng với một cạnh nối từ đỉnh thu đến đỉnh nguồn không yếu hơn nó.

Một thao tác cốt lõi của chúng ta là lấy một đỉnh thu $t$ và một đỉnh nguồn $s$ (chúng không nhất thiết phải nằm trong cùng một thành phần liên thông yếu), nối cạnh $t\to s$ để **làm cho cả $s$ và $t$ đều không còn là đỉnh nguồn hay đỉnh thu nữa** (gọi là Mục tiêu I). Trong trường hợp lý tưởng, thao tác này mỗi lần có thể giảm đi một đỉnh thu và một đỉnh nguồn; ta liên tục thực hiện thao tác đó cho đến khi chỉ còn lại một đỉnh thu hoặc chỉ còn lại một đỉnh nguồn, mà trường hợp đó thì rất tầm thường. Từ đó, ta dự đoán đáp án là giá trị lớn hơn giữa số đỉnh nguồn và số đỉnh thu.

Không khó để nhận thấy, điều kiện cần và đủ để thao tác trên đạt được Mục tiêu I là: $t$ có tiền bối khác $s$, và $s$ có hậu duệ khác $t$. Có thể chứng minh (chứng minh xem ở phần sau) rằng đối với bất kỳ một DAG nào có ít nhất hai đỉnh nguồn và ít nhất hai đỉnh thu, đều tồn tại cặp $(s,t)$ như vậy; nhưng kết luận về sự tồn tại không giúp chúng ta xây dựng phương án, vẫn cần phân tích thêm.

-   Có điều kiện cần và đủ này vẫn khó thu được thuật toán trực tiếp, nguyên nhân chính là sau khi nối cạnh $t\to s$ có thể ảnh hưởng đến tính hợp lệ của các cặp $(s',t')$ khác, điều này khá khó xử lý.

Lưu ý rằng chúng ta biết rất ít về mối quan hệ giữa các đỉnh nguồn và đỉnh thu (ngay cả việc truy vấn nhanh xem một cặp $s-t$ có đi tới nhau được hay không cũng cần tiền xử lý bằng DFS + bitset, mà giới hạn thời gian không cho phép làm vậy), điều này gợi ý rằng chúng ta cần một tính chất nào đó rất tổng quát và mạnh mẽ.

Nhận xét: Số cặp $(s,t)$ không thỏa mãn Mục tiêu I có tối đa $n+m-1$ cặp, trong đó $n$ là số đỉnh nguồn và $m$ là số đỉnh thu.

-   Lý do: Với mỗi cặp $(s,t)$ như vậy, nếu coi nó là một cạnh nối giữa $s$ và $t$, thì đồ thị tạo bởi tất cả các cạnh này có dạng một số đường đi (xích) rời nhau, do đó số cạnh không vượt quá số đỉnh trừ đi một.
-   Động lực để đưa ra nhận xét này là: muốn áp dụng kết luận về sự tồn tại vào thuật toán, bước tiên quyết thường là làm mạnh kết quả định tính thành kết quả định lượng.

Hệ quả: Chọn ngẫu nhiên với xác suất đều một cặp $(s,t)$, xác suất thỏa mãn yêu cầu trên là $\geq \dfrac {(n-1)(m-1)}{nm}$.

-   Lưu ý rằng kết luận này mạnh hơn hẳn kết luận về sự tồn tại đã nêu trước đó.

Hệ quả: Chọn ngẫu nhiên độc lập với xác suất đều liên tiếp $\dfrac {\min(n,m)}2$ cặp $(s,t)$ không có phần tử chung, và thao tác với chúng **lần lượt** (tức nối cạnh $t\to s$), thì xác suất để tất cả các thao tác này đều thỏa mãn Mục tiêu I là $\geq \dfrac 14$.

-   Lý do:

$$
\begin{aligned}
&\phantom{=\ }\dfrac {(n-1)(m-1)}{nm}\cdot\dfrac{(n-2)(m-2)}{(n-1)(m-1)}\cdots\dfrac{(n-k)(m-k)}{(n-k+1)(m-k+1)}\\
&=\dfrac{(n-k)(m-k)}{nm}\\
&\geq \dfrac 14
\end{aligned}
$$

Mà sau khi chọn liên tiếp $k$ cặp $(s,t)$, việc kiểm tra xem chúng có đồng thời thỏa mãn Mục tiêu I hay không rất đơn giản: chỉ cần chạy lại thuật toán nén thành phần liên thông mạnh một lần nữa, kiểm tra xem $n,m$ có đều giảm đi $k$ hay không là được. Lưu ý rằng nếu mỗi lần giảm $k=\dfrac{\min(n,m)}2$, thì $\min(n,m)$ chắc chắn sẽ trở thành 1 trong vòng $O\big(\log(n+m)\big)$ lượt, tức là đã chuyển về trường hợp tầm thường.

???+ note "Mã giả thuật toán"
    ```text
    while(n>1 and m>1):
        randomly choose k=min(n,m)/2 pairs (s,t)
        add edge t->s for all these pairs
        if new_n>n-k or new_m>m-k:
            roll_back()
    solve_trivial()
    ```

Độ phức tạp $O\big((|V|+|E|) \log |V|\big)$.

***

**Nhìn lại**: Chúng ta cần xác định một cặp $(s,t)$ bất kỳ có thể thực hiện được Mục tiêu I, vì vậy chúng ta chọn ngẫu nhiên $(s,t)$.

## Dùng ngẫu nhiên hóa để thu được tính chất của dữ liệu ngẫu nhiên

Nếu dữ liệu của một bài toán được sinh ngẫu nhiên, chúng ta có thể tận dụng các tính chất của dữ liệu ngẫu nhiên để giải quyết nó. Trong một số trường hợp, ngay cả khi dữ liệu không phải được sinh ngẫu nhiên, chúng ta vẫn có thể dùng ngẫu nhiên hóa để gán cho nó một số đặc tính của dữ liệu ngẫu nhiên, từ đó giúp giải quyết bài toán.

### Ví dụ: Phương pháp gia tăng ngẫu nhiên (Random Incremental)

Dãy phần tử được sinh ngẫu nhiên có thể mang tính chất như "số lần thay đổi nghiệm tối ưu tiền tố rất nhỏ về mặt kỳ vọng", và phương pháp gia tăng ngẫu nhiên thu được những tính chất này bằng cách xáo trộn ngẫu nhiên dãy đầu vào.

Xem chi tiết tại [Phương pháp gia tăng ngẫu nhiên](../geometry/random-incremental.md).

### Ví dụ: Lời giải ngẫu nhiên hóa cho [TopCoder MagicMolecule](https://archive.topcoder.com/ProblemStatement/pm/11705)

???+ note "Tóm tắt đề bài"
    Cho một đồ thị vô hướng có $n$ đỉnh và có trọng số trên đỉnh, trong số tất cả các clique (đồ thị con đầy đủ) có kích thước không nhỏ hơn $\dfrac {2n}3$, hãy tìm clique có tổng trọng số đỉnh lớn nhất.
    
    $n\leq 50$

Không khó để nghĩ đến thuật toán chia đôi tập hợp (Meet-in-the-middle). Chia đều tập đỉnh thành hai nửa trái và phải $V_L,V_R$ (kích thước đều là $\dfrac n2$), tính mảng $f_{L,k}$ biểu thị tổng trọng số lớn nhất của tất cả các clique có kích thước $\geq k$ trong tập đỉnh $L\subseteq V_L$. Tiếp theo ta duyệt mọi clique $C_R$ ở nửa bên phải, tính xem ở nửa bên trái có những đỉnh nào nối với tất cả các đỉnh trong $C_R$ (ký hiệu tập đỉnh này là $N_L$), và dùng $f_{N_L,\frac 23 n-|C_R|}+\textit{value}(C_R)$ để cập nhật đáp án.

-   Lưu ý rằng có thể chuyển trạng thái cho mỗi $f_{L,k}$ trong $O(1)$. Cụ thể, lấy $d$ là một phần tử bất kỳ trong $L$, rồi xét hai trường hợp:
    -   Giả sử trong nghiệm tối ưu $d$ không nằm trong clique, thì chuyển từ $f_{L\setminus \{d\},k}$.
    -   Giả sử trong nghiệm tối ưu $d$ nằm trong clique, thì chuyển từ $f_{L\cap N(d),k-1}+\textit{value}(d)$, trong đó $N(d)$ là tập các đỉnh kề của $d$.
    -   Đừng quên dùng $f_{L,k+1}$ để cập nhật $f_{L,k}$.

Cách giải này sẽ bị quá thời gian (TLE). Thử tối ưu:

-   Khi chia đôi tập đỉnh, hãy chia ngẫu nhiên một cách đồng đều. Như vậy, tập đỉnh của nghiệm tối ưu $C_{res}$ cũng sẽ được chia đôi vừa vặn với xác suất đáng kể (tức $|C_{res}\cap V_L|=|C_{res}\cap V_R|$).
    -   Tất nhiên, $|C_{res}|$ có thể là số lẻ. Để đơn giản, ở đây giả sử nó là số chẵn; trường hợp lẻ không làm thay đổi bản chất của lời giải.
    -   Thực nghiệm cho thấy, thử ngẫu nhiên khoảng 20 lần là đã có xác suất rất lớn có ít nhất một lần thỏa mãn tính chất này. Nói cách khác, nếu thuật toán của chúng ta phụ thuộc vào tính chất "$C_{res}$ được chia đều", thì việc lặp lại thuật toán 20 lần và lấy kết quả tốt nhất cũng đảm bảo thu được đáp án đúng với xác suất rất cao.
-   Nhờ tính chất này, ta có thể ép buộc kích thước của clique bên trái $L$ và clique bên phải $C_R$ đều phải $\geq \dfrac n3$. Điều này mang lại hai cải tiến về độ phức tạp:
    -   $f$ có thể bỏ đi chiều lưu kích thước.
    -   Vì chỉ cần xét các clique có kích thước $\geq \dfrac n3$, nên số lượng clique bên trái $L$ và clique bên phải $C_R$ cần xét giảm mạnh xuống còn khoảng $1.8\cdot 10^6$.
-   Điểm nghẽn lúc này trở thành việc tính tổng trọng số của một tập con ở một bên, vì việc này đòi hỏi tiền xử lý $O\big(2^{|V_L|}+2^{|V_R|}\big)$.
    -   Giải pháp: Chia đôi tiếp bên trong $V_L$ và $V_R$; khi truy vấn tổng trọng số của một tập con, chia tập con này thành hai nửa trái phải để truy vấn, rồi cộng kết quả lại.
-   Làm như vậy là có thể vượt qua bài toán này.

***

**Nhìn lại**: Một tập hợp ngẫu nhiên có tính chất "sự chênh lệch số lượng giữa hai nửa được chia ra không quá lớn", và chúng ta thu được tính chất này thông qua việc phân chia ngẫu nhiên.

## Ngẫu nhiên hóa dùng cho Hash

### Ví dụ: [UOJ #207 共价大爷游长沙](https://uoj.ac/problem/207)

???+ note "Tóm tắt đề bài"
    Duy trì một cây thay đổi động và một tập hợp các cặp đỉnh thay đổi động. Bạn cần hỗ trợ:
    
    -   Xóa cạnh, thêm cạnh. Đảm bảo kết quả thu được vẫn là một cây.
    -   Thêm/xóa một cặp đỉnh nào đó.
    -   Cho một cạnh $e$, kiểm tra xem với mọi cặp đỉnh $(s,t)$ trong tập hợp, cạnh $e$ có đều nằm trên đường đi đơn giữa $s$ và $t$ hay không.

Với mỗi cạnh $e$ trong đồ thị, ta định nghĩa tập hợp $S_e$ biểu thị tập các đường đi quan trọng (tức các cặp $(a,b)$ trong đề bài) đi qua cạnh đó. Xét việc duy trì động giá trị Hash của tập $S_e$ cho mỗi cạnh, như vậy ta có thể dễ dàng kiểm tra xem $S_e$ có bằng tập toàn phần hay không (tức $e$ có phải là "con đường bắt buộc" hay không).

Cách Hash là gán cho mỗi cặp $(a,b)$ một số nguyên không âm ngẫu nhiên $H_{(a,b)}$ nhỏ hơn $2^{64}$, sau đó giá trị Hash của một tập hợp chính là tổng XOR của các giá trị $H$ của các phần tử trong đó.

Như vậy, giá trị Hash của bất kỳ tập hợp khác rỗng cố định nào chắc chắn tuân theo phân bố đều trên $R:=\left\{0,1,\cdots,2^{64}-1\right\}$ (nói cách khác, miền giá trị của giá trị Hash là $R$, và xác suất nhận mỗi giá trị là như nhau). Điều này là do:

1.  Một $H_{(a,b)}$ đơn lẻ hiển nhiên tuân theo phân bố đều.
2.  Tổng XOR của hai biến ngẫu nhiên độc lập và tuân theo phân bố đều trên $R$ chắc chắn cũng tuân theo phân bố đều trên $R$. Tự chứng minh không khó.

Từ đó xác suất đúng của thuật toán được đảm bảo.

Còn về cách duy trì giá trị Hash này, chỉ cần sử dụng Link-Cut Tree (LCT) là được.

### Ví dụ: [CodeChef PANIC](https://www.codechef.com/problems/PANIC) và phân tích tỷ lệ lỗi

Hướng giải đại khái của bài này:

1.  Có thể chứng minh[^ref1] $S(N)$ tuân theo một hệ thức truy hồi tuyến tính bậc $O(K)$ theo $N$.
2.  Dùng thuật toán Berlekamp-Massey (BM) để tìm hệ thức truy hồi đó.
3.  Nhờ hệ thức truy hồi, dùng định lý Cayley-Hamilton để tính $S(N)$.

Ở đây chỉ tập trung vào phần thứ hai, tức là cách tìm hệ thức truy hồi của một dãy ma trận. Vì vậy ta chỉ cần xét bài toán sau:

???+ note "Bài toán"
    Cho một dãy ma trận, dãy này tuân theo một hệ thức truy hồi tuyến tính thuần nhất theo modulo $P:=998244353$ (phép nhân vô hướng và phép cộng trong hệ thức truy hồi được định nghĩa là phép nhân vô hướng và phép cộng ma trận), hãy tìm hệ thức truy hồi ngắn nhất.

Nếu một dãy ma trận tuân theo một hệ thức truy hồi $F$, thì từng vị trí (phần tử) của nó cũng chắc chắn tuân theo $F$. Tuy nhiên, nếu tìm hệ thức truy hồi ngắn nhất $F'$ cho một vị trí nào đó, thì $F'$ có thể ngắn hơn $F$, gây ra sai sót.

Giải pháp: Gán cho mỗi vị trí $(i,j)$ của ma trận một trọng số ngẫu nhiên $x_{i,j} < P$, sau đó với mỗi ma trận trong dãy, tính tổng có trọng số của tất cả các vị trí theo modulo $P$, rồi ghép các số tính được từ mỗi ma trận thành một dãy số, cuối cùng chạy thuật toán BM trên dãy số thu được.

Phân tích tỷ lệ lỗi:

-   Giả sử cách làm trên tìm được hệ thức truy hồi $F'$ bậc $l$ khác với $F$ (và hiển nhiên không dài hơn $F$).
-   Vì dãy ma trận không tuân theo $F'$, nên chắc chắn tồn tại một vị trí $(i,j)$ nào đó trong ma trận thỏa mãn dãy số $S_{i,j}$ tương ứng với vị trí đó không tuân theo $F'$ tại một giá trị $N$ nào đó. Nghĩa là:

$$
S(N)_{i,j}-F'_1S(N-1)_{i,j}-\cdots-F'_lS(N-l)_{i,j}\not\equiv 0\pmod {P}
$$

-   Giả sử $(i,j)$ là vị trí duy nhất không tuân theo, thì chắc chắn phải có:

$$
T_{i,j}:=\Big(x_{i,j}\cdot\big(S(N)_{i,j}-F'_1S(N-1)_{i,j}-\cdots-F'_lS(N-l)_{i,j}\big)\bmod P\Big)=0
$$

-   Hiển nhiên điều này chỉ xảy ra khi $x_{i,j}=0$, xác suất là $P^{-1}$.
-   Nếu có nhiều vị trí không tuân theo thì sao?
    -   Với mỗi vị trí $(i,j)$ như vậy, dễ chứng minh $T_{i,j}$ tuân theo phân bố đều trên $R:=\{0,1,\cdots,P-1\}$.
    -   Tổng theo modulo của nhiều biến ngẫu nhiên độc lập nhau và tuân theo phân bố đều trên $R$, vẫn tuân theo phân bố đều trên $R$. Tự chứng minh không khó.
    -   Từ đó tỷ lệ lỗi trong trường hợp này cũng là $P^{-1}$.

### Ví dụ: [UOJ #552 同构判定鸭](https://uoj.ac/problem/552) và phân tích tỷ lệ lỗi

???+ note "Tóm tắt đề bài"
    Cho hai đồ thị có hướng $G_0,G_1$ có trọng số cạnh là các chữ cái thường, bạn cần tính "tập hợp bội (multiset) tạo bởi các string tương ứng với tất cả các đường đi" (có thể là tập vô hạn) cho hai đồ thị này, và kiểm tra xem hai tập hợp bội này có bằng nhau không. Nếu không bằng nhau, bạn cần đưa ra một string ngắn nhất sao cho số lần xuất hiện của nó trong hai tập hợp bội không bằng nhau.

Gọi $f_{K,i,j}$ là giá trị Hash của tập hợp bội tạo bởi tất cả các string tương ứng với mọi đường đi độ dài $j$ bắt đầu từ đỉnh $i$ trong đồ thị $G_K$. Xét từng trạng thái theo thứ tự tăng dần của $j$, khi chuyển trạng thái ta duyệt các cạnh đi ra từ $i$ và ép buộc cạnh đó là cạnh đầu tiên trên đường đi.

Để kiểm tra xem có tồn tại string xấu (khác biệt) có độ dài $=L$ hay không, chỉ cần "gộp" $\{f_{0,*,L}\}$ và $\{f_{1,*,L}\}$ lại rồi so sánh là được (ký tự đại diện `*` ở đây biểu thị mọi đỉnh, ví dụ $\{f_{0,*,L}\}$ biểu thị tập hợp tất cả các $f_{0,i,L}$ với $i$ chạy qua mọi đỉnh). Trong lời giải chính thức[^ref2] đã chứng minh độ dài string xấu ngắn nhất (nếu tồn tại) chắc chắn không vượt quá $n_1+n_2$, nên độ phức tạp của cách giải này là đáng tin cậy.

Tiếp theo xét cách Hash cụ thể. Lưu ý rằng phương pháp Hash thông thường — tức ánh xạ string $a_1a_2\cdots a_k$ sang $\big(a_1+Pa_2+P^2a_3+\cdots+P^{k-1}a_k\big)\bmod Q$, rồi định nghĩa giá trị Hash của tập hợp bội là tổng giá trị Hash của các phần tử trong đó modulo $Q$ — không hoạt động ở đây. Một phản ví dụ là tập `{"ab","cd"}` và tập `{"cb","ad"}` có giá trị Hash giống hệt nhau, bất kể $P,Q$ nhận giá trị gì.

Vấn đề của cách làm trên nằm ở chỗ giá trị Hash của một string là một tổng, do đó từng số hạng trong đó có thể bị tách ra và tổ hợp lại. Để tránh vấn đề này, ta nghĩ đến việc đổi giá trị Hash thành một tích liên tiếp. Ngoài ra, tính giao hoán của phép nhân sẽ làm cho các vị trí khác nhau không thể phân biệt được; để tránh điều này, ta cần gán trọng số khác nhau cho các vị trí khác nhau.

Với mỗi cặp $(c,j)$ (trong đó $c$ là ký tự, $j$ là số nguyên biểu thị vị trí thứ mấy của $c$ trong string), ta đều sinh trước một số ngẫu nhiên $x_{c,j}$. Sau đó ta ánh xạ string $a_1a_2\cdots a_k$ sang $x_{a_1,1}x_{a_2,2}\cdots x_{a_k,k}\bmod Q$ (trong đó $Q$ là một số nguyên tố **được chọn ngẫu nhiên**), rồi định nghĩa giá trị Hash của tập hợp bội là tổng giá trị Hash của các phần tử trong đó modulo $Q$. Tiếp theo phân tích tỷ lệ lỗi của nó.

???+ note "(*) Bổ đề Schwartz–Zippel"
    Cho $f\in F[z_1,\cdots,z_k]$ là một đa thức khác không $k$ biến bậc $d$ trên trường $F$, cho $S$ là một tập con hữu hạn của $F$, khi đó có tối đa $d\cdot |S|^{k-1}$ bộ $(z_1,\cdots,z_k)\in S^k$ thỏa mãn $f(z_1,\cdots,z_k)=0$.
    
    ??? note "Nếu bạn không biết trường (field) là gì"
        Bạn chỉ cần nhớ hai thứ này đều là trường:
        
        1.  Hệ thặng dư modulo số nguyên tố, cùng với các phép toán trên đó.
        2.  Tập số thực, cùng với các phép toán trên đó.
    
    Hệ quả: Nếu $z_1,\cdots,z_k$ đều được chọn ngẫu nhiên độc lập với xác suất đều trong $S$, thì $\mathrm{Pr}\big[f(z_1,\cdots,z_k)=0\big]\leq \dfrac d{|S|}$.

Gọi $F$ là trường tương ứng với hệ thặng dư modulo $Q$, thì với một $L\leq n_1+n_2$, $\sum\limits_i f_{0,i,L}$ và $\sum\limits_i f_{1,i,L}$ lần lượt tương ứng với một đa thức nhiều biến bậc $L$ trên $F$ theo tập biến $\{x_{*,*}\}$, hãy ký hiệu hai đa thức này là $P_0,P_1$.

Giả sử hai tập hợp bội string khác nhau có giá trị Hash giống nhau, thì có hai khả năng:

1.  $P_0\equiv P_1\pmod {Q}$, tức hệ số của mọi hạng tử trong $P_0,P_1$ đều bằng nhau từng đôi một theo modulo $Q$.
2.  $P_0\not\equiv P_1\pmod {Q}, P_0(x_{*,*})\equiv P_1(x_{*,*})\pmod {Q}$, tức $P_0,P_1$ tuy không đồng nhất, nhưng bộ $\{x_{*,*}\}$ mà chúng ta chọn lại tình cờ làm cho giá trị của chúng tại điểm này bằng nhau.

Phân tích xác suất xảy ra trường hợp đầu:

-   Nhận xét: Với mọi $A\neq B; A,B\leq N$ và số nguyên tố được chọn ngẫu nhiên $Q\leq Q_{\max}$, luôn có:

$$
\mathrm{Pr}\big[A\equiv B\pmod {Q}\big]=O\Big(\dfrac{\log N \log Q_{max}}{Q_{max}}\Big)
$$

-   Điều này là do: số $Q$ làm cho $A\equiv B$ thỏa mãn $Q\big|(A-B)$, có $\omega(A-B)\leq \log_2 N$ số $Q$ như vậy; còn theo định lý số nguyên tố, số lượng số nguyên tố phân biệt không vượt quá $Q_{\max}$ lại có $\Theta\Big(\dfrac {Q_{\max}}{\log Q_{\max}}\Big)$ số. Chia hai đại lượng này cho nhau sẽ thu được công thức trên.
-   Trong nhận xét trên, lấy $A,B$ (thỏa mãn $A\neq B$) là hệ số của một hạng tử cụ thể nào đó trong $P_0,P_1$ (cũng chính là số lần xuất hiện của string tương ứng với hạng tử đó trong $G_0,G_1$), dễ thấy $A,B\leq (m_1+m_2)^{L}$, thu được:

$$
\mathrm{Pr}\big[A\equiv B\pmod {Q}\big]=O\Big(\dfrac{L\log (m_1+m_2) \log Q_{max}}{Q_{max}}\Big)
$$

-   Do đó chọn $Q_{\max}\approx 10^{12}$ là quá đủ. Nếu máy tính không hỗ trợ tính toán số nguyên lớn như vậy, có thể thay thế bằng Hash kép (double hash).

Phân tích xác suất xảy ra trường hợp sau:

-   Trong bổ đề Schwartz–Zippel:
    -   Lấy trường $F$ là trường tương ứng với hệ thặng dư modulo $Q$
    -   Lấy $f(x_{*,*})=P_0(x_{*,*})-P_1(x_{*,*})$ là đa thức khác không bậc $L$
    -   Lấy $S=F$
-   Thu được: Xác suất cần tìm $\leq \dfrac LQ$.

Lưu ý rằng chúng ta cần đảm bảo tính đúng đắn cho mọi $L$, nên để đảm bảo chặt chẽ, còn cần dùng Union Bound (xem phần sau) để giải thích.

Trong thực tế ta không nhất thiết phải chọn ngẫu nhiên modulo, bởi vì — ví dụ như — dùng ngày sinh của chính mình làm modulo thì thực chất đã tương đương với một số ngẫu nhiên rồi.

### Ví dụ: (\*) Số phần tử phân biệt trong ma trận con

???+ note "Bài toán"
    Cho một ma trận $n\times m$, có $q$ truy vấn hỏi số lượng phần tử phân biệt trong một ma trận con liên tiếp, yêu cầu thuật toán trực tuyến (online).
    
    Cho phép sai số tương đối $\epsilon$ và tỷ lệ lỗi $\delta$, nói cách khác, bạn phải đưa ra câu trả lời có sai số tương đối so với đáp án đúng không vượt quá $\epsilon$ cho ít nhất $(1-\delta)q$ truy vấn.
    
    $n\cdot m\leq 2\cdot10^5;q\leq 10^6;\epsilon=0.5,\delta=0.2$

Bổ đề: Cho $X_{1\cdots k}$ là các biến ngẫu nhiên độc lập nhau và có phân bố đều trên $[0,1]$, khi đó $\mathrm{E}\big[\min\limits_i X_i\big]=\dfrac 1{k+1}$.

-   Chứng minh: Xét một đường tròn đơn vị, trên đó phân bố $k+1$ điểm có **vị trí tương đối** ngẫu nhiên đều, lần lượt tại các vị trí $0,X_1,X_2,\cdots,X_k$. Khi đó $\min\limits_i X_i$ chính bằng độ dài của một khoảng trống cụ thể trong $k+1$ khoảng trống. Mà vì các khoảng trống này có tính "đối xứng" với nhau, nên độ dài kỳ vọng của bất kỳ khoảng trống cụ thể nào trong số chúng đều là $\dfrac 1{k+1}$.

Chúng ta lấy $k$ là số lượng phần tử phân biệt, và dựa vào bổ đề trên để suy ngược từ $\min\limits_i X_i$ ra $k$.

Xét việc sử dụng một hàm Hash nào đó để ánh xạ ngẫu nhiên đều và độc lập mỗi phần tử trong ma trận sang một số thực trong $[0,1]$, sao cho các phần tử bằng nhau sẽ ánh xạ sang các số thực bằng nhau. Như vậy, các số thực tương ứng với tất cả các phần tử trong một ma trận con, sau khi loại bỏ trùng lặp, chính là một thể hiện của tập $\{X_1,\cdots,X_k\}$ ở trên, trong đó $k$ bằng số lượng phần tử phân biệt trong ma trận con.

Từ đó ta thu được thuật toán:

1.  Gán giá trị Hash trong $[0,1]$ cho các phần tử trong ma trận. Để đảm bảo tính ngẫu nhiên, hàm Hash có thể cài đặt trực tiếp bằng `map` và bộ sinh số ngẫu nhiên, tức là hễ gặp một giá trị mới chưa từng xuất hiện thì sinh ngẫu nhiên cho nó một giá trị Hash.
2.  Khi trả lời truy vấn, tìm cách tính giá trị nhỏ nhất $M$ của các giá trị Hash trong ma trận con, và xuất ra $\dfrac 1M-1$.

Tuy nhiên, thuật toán này không thể làm ta hài lòng. Kỳ vọng của giá trị xuất ra là $\mathrm{E}\Big[\dfrac 1{\min\limits_i X_i}-1\Big]$, nhưng trên thực tế giá trị này không bằng $\dfrac 1{\mathrm{E}\big[\min\limits_i X_i\big]}-1=k$, mà (có thể chứng minh là) bằng $\infty$.

Nói cách khác, ta không thể đưa trực tiếp giá trị đơn lẻ của $\min\limits_i X_i$ xuống mẫu số, mà phải tính kỳ vọng của nó trước, rồi mới đưa giá trị kỳ vọng đó xuống mẫu số.

Làm sao để tính giá trị kỳ vọng? Lấy trung bình của nhiều lần ngẫu nhiên.

Ta dùng $C$ bộ hàm Hash khác nhau để thực hiện riêng rẽ quá trình trên, khi trả lời truy vấn thì tính $C$ giá trị $M$ khác nhau, rồi tính trung bình cộng $\overline M$ của chúng, sau đó xuất ra $\big(\overline M\big)^{-1}-1$.

Thực nghiệm cho thấy chọn $C\approx 80$ là đủ đáp ứng yêu cầu. Chứng minh chặt chẽ rất rườm rà nên xin lược bỏ ở đây.

Cuối cùng, làm sao tìm giá trị nhỏ nhất trong ma trận con? Dùng Sparse Table 2D là được, tiền xử lý $O(nm\log n\log m)$, trả lời truy vấn $O(1)$.

## Các ứng dụng khác của ngẫu nhiên hóa trong thuật toán

Các vai trò khác của ngẫu nhiên hóa còn bao gồm:

-   Tránh bị người tạo test dùng dữ liệu nhắm mục tiêu để đánh rớt (hack/anti-test). Ví dụ xáo trộn ngẫu nhiên thứ tự các đỉnh kề khi tìm kiếm.
-   Đảm bảo các "thao tác" được thực hiện trong quá trình chạy thuật toán có tính đồng đều (theo một nghĩa nào đó). Ví dụ thuật toán [Simulated Annealing](../misc/simulated-annealing.md).

Trong những bối cảnh này, ngẫu nhiên hóa thường (nhưng không phải luôn luôn) gắn liền với các cách làm "chữa cháy", "ăn điểm thành phần" (cheese).

### Ví dụ: [「TJOI2015」线性代数](https://loj.ac/problem/2100)

Thuật toán chuẩn của bài này là luồng trên mạng, nhưng ở đây ta áp dụng cách làm ngẫu nhiên như sau:

-   Mỗi lần chọn ngẫu nhiên một vị trí, đảo bit vị trí này, kiểm tra giá trị và cập nhật đáp án.

??? note "Code"
    ```cpp
    #include <algorithm>
    #include <cstdlib>
    #include <cstring>
    #include <iostream>
    
    int n;
    
    int a[510], b[510], c[510][510], d[510];
    int p[510], q[510];
    
    int maxans = 0;
    
    void check() {
      memset(d, 0, sizeof d);
      int nowans = 0;
      for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) d[i] += a[j] * c[i][j];
      for (int i = 1; i <= n; i++) nowans += (d[i] - b[i]) * a[i];
      maxans = std::max(maxans, nowans);
    }
    
    int main() {
      srand(19260817);
      std::cin >> n;
      for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) std::cin >> c[i][j];
      for (int i = 1; i <= n; i++) std::cin >> b[i];
      for (int i = 1; i <= n; i++) a[i] = 1;
      check();
      for (int T = 1000; T; T--) {
        int tmp = rand() % n + 1;
        a[tmp] ^= 1;
        check();
      }
      std::cout << maxans << '\n';
    }
    ```

### Ví dụ: (\*) Đống ngẫu nhiên (Randomized Heap)[^ref3]

Cách cài đặt phổ biến nhất cho đống có thể gộp (mergeable heap) có lẽ là Leftist Tree, đảm bảo độ phức tạp khi gộp bằng cách duy trì độ cao cây để cây lệch trái. Tuy nhiên việc duy trì độ cao cây hơi phiền phức, chúng ta muốn tránh càng nhiều càng tốt.

Khi đó ta có thể cân nhắc sử dụng đống ngẫu nhiên, tức là không đổi chỗ hai con dựa theo độ cao cây mà đổi chỗ ngẫu nhiên.

???+ note "Code"
    ```cpp
    struct Node {
      int child[2];
      long long val;
    } nd[100010];
    
    int root[100010];
    
    int merge(int u, int v) {
      if (!(u && v)) return u | v;
      int x = rand() & 1, p = nd[u].val > nd[v].val ? u : v;
      nd[p].child[x] = merge(nd[p].child[x], u + v - p);
      return p;
    }
    
    void pop(int &now) { now = merge(nd[now].child[0], nd[now].child[1]); }
    ```

Đống ngẫu nhiên không có bất kỳ yêu cầu cứng hay mềm nào đối với hình dạng của đống; độ phức tạp kỳ vọng của thao tác gộp đúng với mọi cặp đống (làm tham số cho hàm `merge`). Chứng minh dưới đây.

???+ note "Chứng minh độ phức tạp kỳ vọng"
    Ta sẽ chứng minh rằng, với mọi đống $A$, bắt đầu từ nút gốc và mỗi lần chọn ngẫu nhiên đi xuống trái hoặc phải (cho đến khi không còn đường đi), giá trị kỳ vọng của độ dài đường đi (tức số đỉnh trên đường đi) là $h(A)\leq\log_2 (|A|+1)$.
    
    -   Lưu ý rằng trong quá trình trên, độ phức tạp kỳ vọng khi gộp hai đống $A,B$ là $O\big(h(A)+h(B)\big)$, nên kết luận trên có thể đảm bảo độ phức tạp kỳ vọng của đống ngẫu nhiên.
    
    Chứng minh bằng quy nạp toán học. Trường hợp cơ sở là $A$ rỗng, khi đó hiển nhiên đúng. Dưới đây giả sử $A$ khác rỗng.
    
    Giả sử hai cây con của $A$ lần lượt là $L,R$, thì:
    
    $$
    \begin{align} h(A)
    &=1+\frac{h(L)+h(R)}2
    \\&\leq1+\frac{\log_2(|L|+1)+\log_2(|R|+1)}2
    \\&=\log_2{2\sqrt{(|L|+1)(|R|+1)}}
    \\&\leq\log_2{\frac{2\big((|L|+1)+(|R|+1)\big)}2}
    \\&=\log_2{(|A|+1)} \end{align}
    $$
    
    Điều phải chứng minh.

## Kỹ thuật chứng minh liên quan đến tính ngẫu nhiên

Dưới đây liệt kê một vài kỹ thuật khá hữu ích.

Tất nhiên, chỉ vài mục ít ỏi này không thể là tất cả; nếu bạn biết một kỹ thuật nào đó chưa được liệt kê, rất hoan nghênh bạn đóng góp bổ sung.

### Phân tích cận trên xác suất

Xem chi tiết tại trang [Bất đẳng thức xác suất](../math/probability/concentration-inequality.md).

Ngoài các bất đẳng thức được đề cập trong trang trên, trong quá trình suy diễn cũng thường dùng đến kết luận sau:

**Sử dụng hằng số tự nhiên**: $\Big(1-\dfrac{1}{n}\Big)^n\leq \dfrac{1}{\mathrm{e}},\forall n\geq1$

-   Vế trái đơn điệu tăng theo $n\geq 1$ và có giới hạn tại $+\infty$ là $\dfrac{1}{\mathrm{e}}$, do đó có kết luận này.
-   Điều này cho ta biết rằng, nếu có $n$ biến cố độc lập nhau, xác suất xảy ra của mỗi biến cố là $1-\dfrac 1n$, thì xác suất để tất cả chúng cùng xảy ra tối đa là $\dfrac{1}{\mathrm{e}}$.

### Tư tưởng "Ghép cặp" (Coupling)

Tư tưởng "ghép cặp" thường được dùng để xử lý đồng thời nhiều hơn một đối tượng có tính ngẫu nhiên, hoặc xử lý đồng thời đối tượng ngẫu nhiên và đối tượng xác định.

#### Dẫn nhập: Tính liên thông của đồ thị ngẫu nhiên

???+ note "Bài toán"
    Với $n \in \mathbf{N}^*; p,q\in [0,1]$ và $q\leq p$, hãy chứng minh: giá trị kỳ vọng của số thành phần liên thông của đồ thị ngẫu nhiên $G_1(n,p)$ không vượt quá giá trị kỳ vọng của số thành phần liên thông của đồ thị ngẫu nhiên $G_2(n,q)$. Ở đây $G(n,\alpha)$ biểu thị một đơn đồ thị vô hướng $G$ có $n$ đỉnh, trong đó mỗi cạnh trong số $\dfrac {n(n-1)}2$ cạnh có thể có đều xuất hiện với xác suất $\alpha$, và các xác suất này độc lập với nhau.

Kết luận này trông có vẻ quá đỗi tự nhiên, nhưng để chứng minh chặt chẽ lại không hề dễ dàng.

???+ note "Ý tưởng chứng minh"
    Ta tưởng tượng hai đồ thị này lần lượt sử dụng một bộ sinh số ngẫu nhiên 01 để biết mỗi cạnh có tồn tại hay không, trong đó bộ sinh $T_1$ của $G_1$ mỗi lần xuất ra 1 với xác suất $p$, bộ sinh $T_2$ của $G_2$ mỗi lần xuất ra 1 với xác suất $q$. Như vậy, để xây dựng một đồ thị, chỉ cần chạy bộ sinh tương ứng $\dfrac {n(n-1)}2$ lần là được.
    
    Bây giờ ta gộp hai bộ sinh làm một. Xét bộ sinh số ngẫu nhiên $T$, mỗi lần xuất ra 0 với xác suất $q$, xuất ra 1 với xác suất $p-q$, xuất ra 2 với xác suất $1-p$. Nếu ta chạy bộ sinh $T$ này $\dfrac {n(n-1)}2$ lần, ta có thể đồng thời xây dựng được cả $G_1$ và $G_2$. Cụ thể, nếu đầu ra là 2 thì coi như cả $G_1$ và $G_2$ đều không có cạnh đang xét; nếu đầu ra là 1 thì coi như chỉ có $G_1$ có cạnh đang xét; nếu đầu ra là 0 thì coi như cả $G_1$ và $G_2$ đều có cạnh đang xét.
    
    Dễ dàng kiểm chứng, $G_1$ và $G_2$ được sinh ra như vậy hoàn toàn phù hợp với định nghĩa của chúng, hơn nữa trong mọi thể hiện, tập cạnh của $G_2$ luôn là tập con của tập cạnh của $G_1$. Do đó trong mọi thể hiện, số thành phần liên thông của $G_2$ đều không nhỏ hơn số thành phần liên thông của $G_1$; vậy nên giá trị kỳ vọng tự nhiên cũng thỏa mãn quan hệ lớn nhỏ tương tự.

Tư tưởng được dùng trong đoạn chứng minh này gọi là "ghép cặp" (coupling), có thể hiểu theo nghĩa đen. Trong ví dụ này, nó thể hiện ở việc gộp hai quá trình ngẫu nhiên vốn độc lập thành một.

#### Ứng dụng: [NERC 2019 Problem G: Game Relics](https://codeforces.com/contest/1267/problem/G)

???+ note "Tóm tắt đề bài"
    Có một số món đồ, mỗi món có giá $c_i$. Bạn muốn sở hữu tất cả các món đồ, vì vậy bạn có thể tùy ý thực hiện hai loại thao tác:
    
    1.  Chọn một món đồ $i$ chưa sở hữu, bỏ ra $c_i$ tiền để mua nó.
    2.  Bỏ ra $x$ tiền để rút ngẫu nhiên với xác suất đều một món từ tất cả các món đồ (bao gồm cả những món đã sở hữu). Nếu chưa sở hữu món đồ đó thì nhận trực tiếp nó; ngược lại thì không nhận được gì, nhưng sẽ được hoàn lại $\dfrac x2$ tiền. $x$ là hằng số đầu vào.
    
    Hỏi chi phí kỳ vọng dưới chiến lược tối ưu.

Nhận xét: Nếu chọn rút đồ, thì chắc chắn sẽ rút liên tục cho đến khi nhận được một món đồ mới.

-   Lý do: Nếu rút một lần mà không nhận được món đồ mới, thì trạng thái mới giống hệt như trạng thái trước khi rút đồ, do đó nếu hành động tối ưu ở trạng thái cũ là "rút một phát", thì hành động tối ưu ở trạng thái mới chắc chắn cũng là "rút thêm phát nữa".

Ta có thể tính được $f_k$ biểu thị: nếu hiện tại đã sở hữu $k$ món đồ khác nhau, thì kỳ vọng phải tốn bao nhiêu tiền mới rút được một món đồ mới. Dựa theo nhận xét vừa rồi, ta có thể coi trực tiếp $f_k$ như một chi phí cố định, tức chuyển về bài toán "mỗi lần tốn $f_k$ tiền để nhận ngẫu nhiên một món đồ mới".

???+ note "Tính toán chi phí kỳ vọng"
    Hiển nhiên $f_k=\dfrac x2 \cdot (R-1)+x$, trong đó $R$ biểu thị số lần rút kỳ vọng để nhận được món đồ mới.
    
    Bổ đề: Nếu một đồng xu có xác suất tung ra mặt ngửa là $p$, thì số lần tung kỳ vọng để lần đầu tiên ra mặt ngửa là $\dfrac 1p$.
    
    -   Hiểu theo cảm tính: $\dfrac 1p \cdot p = 1$, nên tung ngần ấy lần thì kỳ vọng được 1 lần mặt ngửa, nghe rất hợp lý.
    -   Cách hiểu cảm tính này có thể được làm chặt chẽ thông qua [Luật số lớn](https://en.wikipedia.org/wiki/Law_of_large_numbers), tức xét $n\to \infty$ lần thí nghiệm "liên tục tung đồng xu cho đến khi ra mặt ngửa". Chi tiết suy diễn xin lược bỏ.
    -   Một cách chứng minh khả thi khác là thay thẳng định nghĩa của kỳ vọng vào rồi tính trực tiếp. Chi tiết suy diễn xin lược bỏ.
    
    Hiển nhiên xác suất một lần rút được món đồ mới là $\dfrac {n-k}n$, vậy $R=\dfrac n{n-k}$.

Kết luận: Chiến lược tối ưu chắc chắn là rút một số lần trước, sau đó mua hết tất cả các món đồ chưa rút được.

Kết luận này phù hợp với trực giác, vì $f_k$ tăng dần theo $k$, rút sớm có vẻ thực sự tốt hơn rút muộn một chút.

???+ note "Chứng minh"
    Trước tiên xét chứng minh một trường hợp đặc biệt. Ta sẽ chứng minh:
    
    -   Quá trình ngẫu nhiên $A$: Mua món đồ $x$ trước, sau đó liên tục rút cho đến khi có được tất cả các món đồ
    -   ……chắc chắn không tốt hơn……
    -   Quá trình ngẫu nhiên $B$: Liên tục rút cho đến khi có được tất cả các món đồ ngoài $x$, sau đó nếu vẫn chưa có $x$ thì mua nó
    
    Xét việc cho quá trình ngẫu nhiên $A$ và quá trình ngẫu nhiên $B$ sử dụng chung một bộ sinh số ngẫu nhiên. Tức là, lần rút thứ nhất của $A$ và lần rút thứ nhất của $B$ sẽ rút trúng cùng một phần tử, lần thứ hai, lần thứ ba…… cũng tương tự.
    
    Hiển nhiên, lúc này số lần rút của $A$ và $B$ chắc chắn bằng nhau. Đối với một món đồ $y\neq x$ được $A$ rút trúng, nhận thấy rằng:
    
    -   Số món đồ đã sở hữu tại thời điểm $A$ rút trúng $y$, chắc chắn lớn hơn hoặc bằng số món đồ đã sở hữu tại thời điểm $B$ rút trúng $y$.
    
    Do đó chi phí rút một lần của $B$ không cao hơn chi phí rút một lần của $A$, suy ra tổng chi phí rút của $B$ cũng không cao hơn $A$.
    
    Hiển nhiên chi phí mua của $B$ cũng không cao hơn $A$. Tóm lại, $B$ chắc chắn không tệ hơn $A$.
    
    Sau đó có thể dùng quy nạp toán học để mở rộng kết luận này ra trường hợp tổng quát. Cụ thể, mỗi lần ta tìm lần mua cuối cùng trong chiến lược hiện tại, rồi dựa theo kết luận trên, dời lần mua này về cuối cùng chắc chắn không tệ hơn. Chi tiết xin lược bỏ.

Dựa trên kết luận này, ta tiếp tục chuyển đổi bài toán một cách tương đương: đổi thao tác "chọn một món đồ và trả mức giá tương ứng để mua" thành "chọn ngẫu nhiên một món đồ chưa sở hữu và trả mức giá tương ứng để mua". Lý do cho tính tương đương là vì việc mua chỉ dùng để dọn nốt phần còn lại, nên chọn trúng món nào cũng không quan trọng.

Bây giờ ta nhận thấy, "rút" và "mua" về bản chất đã trở thành cùng một thao tác, sự khác biệt duy nhất chỉ nằm ở cái giá phải trả khác nhau. Việc chọn mua hay rút hoàn toàn không ảnh hưởng đến thứ tự nhận được các món đồ, hơn nữa mọi thứ tự nhận được các món đồ đều có xác suất bằng nhau.

Nhận xét: Tại một thời điểm nào đó, ta nên chọn mua khi và chỉ khi chi phí cho lần rút tiếp theo (được xác định bởi số món đồ đã rút được) lớn hơn giá trung bình của các món đồ còn lại (nếu bằng nhau thì chọn thế nào cũng được).

-   Có thể chứng minh rằng, theo thời gian, tốc độ tăng của chi phí rút chắc chắn không thấp hơn tốc độ tăng của giá trung bình các món đồ còn lại. Điều này chứng tỏ "điểm tới hạn" chuyển từ rút sang mua chỉ có duy nhất một điểm, càng củng cố thêm kết luận trước đó.

Cuối cùng, ta duyệt qua tất cả các trạng thái có thể có (tức tập hợp các phần tử đã sở hữu), tính xác suất xuất hiện trạng thái này (số cách sắp xếp các phần tử đã có chia cho tổng số cách sắp xếp), nhân với chi phí của quyết định tối ưu ở trạng thái hiện tại (được xác định bởi số phần tử đã sở hữu và tổng giá các món đồ còn lại), rồi cộng tất cả lại là xong. Quá trình này có thể tối ưu bằng Quy hoạch động (DP) dạng túi (knapsack), từ đó vượt qua bài toán này.

***

**Nhìn lại**: Có thể thấy, kỹ thuật ghép cặp đã được sử dụng hai lần trong bài này. Lần thứ nhất là trong quá trình chứng minh, cho hai quá trình ngẫu nhiên dùng chung một nguồn ngẫu nhiên; lần thứ hai là biến việc mua thành mua ngẫu nhiên (tức đưa vào nguồn ngẫu nhiên), qua đó làm cho hai thao tác mua và rút về bản chất được "ghép cặp" thành cùng một thao tác (tức cho thao tác rút và thao tác mua dùng chung một nguồn ngẫu nhiên).

## Tài liệu tham khảo

[^ref1]: [PANIC - Editorial](https://discuss.codechef.com/t/panic-editorial/80145)

[^ref2]: [UOJ NOI Round #4 Day2 题解](https://peehs-moorhsum.blog.uoj.ac/blog/6375)

[^ref3]: [Anna Gambin and Adam Malinowski, Randomized Meldable Priority Queues](https://www.researchgate.net/publication/2801527_Randomized_Meldable_Priority_Queues)
