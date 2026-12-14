author: leoleoasd, yzxoi, Estrella-Explore

Trang này sẽ giới thiệu sơ lược về dạng bài toán xây dựng.

## Giới thiệu

Bài toán xây dựng (Constructive) là một dạng bài thường gặp trong các kỳ thi.

Xét về mặt hình thức, đáp án của bài toán thường mang một quy luật nhất định, giúp cho khi kích thước bài toán tăng lên nhanh chóng, ta vẫn có cơ hội tìm ra đáp án một cách tương đối dễ dàng.

Điều này đòi hỏi khi giải bài cần suy nghĩ xem sự gia tăng kích thước bài toán ảnh hưởng như thế nào đến đáp án, và liệu ảnh hưởng đó có thể tổng quát hóa được hay không. Ví dụ, khi thiết kế phương pháp Quy hoạch động (DP), ta cần cân nhắc việc chuyển từ một trạng thái sang trạng thái kế tiếp sẽ gây ra ảnh hưởng gì.

## Đặc điểm

Một đặc điểm nổi bật của bài toán xây dựng là mức độ tự do cao, tức là một bài toán có thể có nhiều cách xây dựng khác nhau, nhưng sẽ có một cách tương đối đơn giản thỏa mãn yêu cầu đề bài. Thoạt nhìn thì việc này có vẻ như nới lỏng yêu cầu và làm bài toán trở nên dễ hơn, nhưng trong nhiều trường hợp, chính mức độ tự do cao này lại khiến bài toán không có hướng đi rõ ràng và không biết bắt đầu từ đâu.

Một đặc điểm khác của bài toán xây dựng là hình thức linh hoạt, biến hóa đa dạng. Không tồn tại một lời giải tổng quát hay khuôn mẫu chung nào có thể giải quyết mọi bài toán xây dựng, thậm chí rất khó để tìm ra điểm chung trong hướng tư duy giải bài.

## Bài tập ví dụ

Dưới đây sẽ liệt kê một số bài tập ví dụ giúp bạn đọc cảm nhận được những ý tưởng cốt lõi của dạng bài xây dựng và gợi mở hướng tư duy. Khuyến khích các bạn suy nghĩ thật kỹ trước khi xem lời giải, đồng thời hoan nghênh mọi người cùng tham gia chia sẻ những bài toán xây dựng thú vị.

### Ví dụ 1

???+ note "[Codeforces Round #384 (Div. 2) C.Vladik and fractions](http://codeforces.com/problemset/problem/743/C)"
    Xây dựng ba số nguyên dương đôi một khác nhau $x,y,z$ sao cho với $n$ cho trước, thỏa mãn $\dfrac{1}{x}+\dfrac{1}{y}+\dfrac{1}{z}=\dfrac{2}{n}$.

??? note "Hướng dẫn giải"
    Từ ví dụ mẫu thứ hai có thể thấy được cách xây dựng của bài toán này.
    
    Ta có thể tách $\dfrac{2}{n}$ thành $\dfrac{1}{n}+\dfrac{1}{n}$, sau đó viết số hạng thứ hai thành $\dfrac{1}{n+1}+\dfrac{1}{n(n+1)}$. Do đó $n,n+1,n(n+1)$ chính là một bộ nghiệm hợp lệ. Đặc biệt, khi $n=1$ thì vô nghiệm, vì tổng nghịch đảo của ba số nguyên dương phân biệt tối đa là $1+\dfrac{1}{2}+\dfrac{1}{3}<2$.

### Ví dụ 2

???+ note "[Luogu P3599 Koishi Loves Construction](https://www.luogu.com.cn/problem/P3599)"
    Task 1: Hãy kiểm tra xem có thể xây dựng một hoán vị độ dài $n$ của $1\dots n$ sao cho $n$ tổng tiền tố của nó đôi một khác nhau theo modulo $n$ hay không, và nếu có hãy xây dựng nó.
    
    Task 2: Hãy kiểm tra xem có thể xây dựng một hoán vị độ dài $n$ của $1\dots n$ sao cho $n$ tích tiền tố của nó đôi một khác nhau theo modulo $n$ hay không, và nếu có hãy xây dựng nó.

??? note "Hướng dẫn giải"
    Cả hai nhiệm vụ khi $n=1$ đều lấy trực tiếp hoán vị $[1]$. Dưới đây xét $n>1$.
    
    Đối với Task 1:
    
    Khi $n$ là số lẻ, không thể xây dựng được lời giải hợp lệ; khi $n$ là số chẵn, có thể xây dựng một dãy số có dạng $n,1,n-2,3,\cdots$.
    
    Trước hết, ta nhận thấy $n$ chắc chắn phải xuất hiện ở vị trí đầu tiên của dãy số, nếu không thì hai tổng tiền tố ngay trước và sau khi $n$ xuất hiện chắc chắn sẽ rơi vào tình huống bằng nhau theo modulo $n$;
    
    Tiếp theo, ta xét cách xây dựng toàn bộ dãy số:
    
    Thử xây dựng dãy tổng tiền tố để suy ra dãy ban đầu; ta nhận thấy hiệu của hai tổng tiền tố liên tiếp (cộng thêm phần tử đầu tiên) phải đôi một khác nhau theo modulo $n$, vì dãy hiệu của dãy tổng tiền tố tương ứng với hoán vị ban đầu.
    
    Vì vậy ta thử lấy dãy tổng tiền tố theo modulo $n$ có dạng
    
    $$
    0,1,-1,2,-2,\cdots
    $$
    
    để xây dựng dãy số này, không khó để thấy rằng nó thỏa mãn hoàn hảo mọi điều kiện ràng buộc.
    
    Đối với Task 2:
    
    Khi $n$ là hợp số khác $4$, không thể xây dựng được lời giải hợp lệ; khi $n=4$ thì lấy riêng dãy $[1,3,2,4]$. Khi $n$ là số nguyên tố, có thể xây dựng một dãy số có dạng $1,\dfrac{2}{1},\dfrac{3}{2},\cdots,\dfrac{n-1}{n-2},n$, trong đó phép chia biểu thị việc nhân với [nghịch đảo modulo](../math/number-theory/inverse.md) $n$ rồi lấy phần tử đại diện trong đoạn $[1,n]$.
    
    Trước tiên xét xem khi nào thì có nghiệm:
    
    Khi $n$ là hợp số khác $4$ thì vô nghiệm. Bởi vì với một hợp số như vậy, tồn tại hai số nhỏ hơn nó là $p,q$ sao cho $p\times q \equiv 0 \pmod n$, chẳng hạn $(3\times6)\bmod 9=0$. Khi đó, sau khi cả $p$ và $q$ đều đã xuất hiện, tích tiền tố của dãy sẽ luôn bằng $0$, do đó hợp số khác $4$ vô nghiệm. Trường hợp đặc biệt, $4=2\times 2$, không có cặp $p,q$ thỏa mãn điều kiện, nên tồn tại lời giải hợp lệ.
    
    Ta xét cách xây dựng dãy số này:
    
    Với cùng tư duy như Task 1, ta nhận thấy $1$ chắc chắn phải xuất hiện ở vị trí đầu tiên của dãy, nếu không thì hai tích tiền tố trước và sau khi $1$ xuất hiện chắc chắn sẽ bằng nhau; còn $n$ chắc chắn phải xuất hiện ở vị trí cuối cùng của dãy, vì mọi tích tiền tố sau vị trí của $n$ đều đồng dư $0$ theo modulo $n$. Sau khi phân tích một vài bộ ví dụ mẫu mà đề bài đưa ra, ta thấy trong mọi ví dụ đều có một lời giải hợp lệ thỏa mãn tích tiền tố theo modulo $n$ là $1,2,3,\cdots,n$, do đó ta có thể xây dựng dãy số như đã nêu ở trên để thỏa mãn điều kiện này. Như vậy ta chỉ cần chứng minh $n$ số này đôi một khác nhau là đủ.
    
    Ta nhận thấy các số này đều là nghịch đảo modulo của $1 \cdots n-2$ cộng thêm $1$, do đó chúng đôi một khác nhau, bài toán được giải quyết.

### Ví dụ 3

???+ note "[AtCoder Grand Contest 032 B](https://atcoder.jp/contests/agc032/tasks/agc032_b)"
    Cho một số nguyên $N$, hãy xây dựng một đồ thị vô hướng gồm $N$ đỉnh. Đánh số các đỉnh từ $1\ldots N$, yêu cầu thỏa mãn các điều kiện sau:
    
    -   Đây là một đơn đồ thị liên thông.
    -   Tồn tại một số nguyên $S$ sao cho với mọi đỉnh bất kỳ, tổng chỉ số các đỉnh kề với nó đều bằng $S$.
    
    Dữ liệu đầu vào đảm bảo có nghiệm.

??? note "Hướng dẫn giải"
    Thông qua việc phân tích các trường hợp $n=3,4,5$, ta có thể tìm ra một hướng xây dựng.
    
    Xây dựng một đồ thị $k$-phía đầy đủ, đảm bảo tổng các đỉnh trong $k$ phần này bằng nhau. Khi đó giá trị $S$ của mỗi đỉnh đều bằng nhau và bằng
    
    $$
    S=\dfrac{(k-1)\sum_{i=1}^{n}i}{k}.
    $$
    
    Nếu $n$ là số chẵn, ta có thể ghép cặp đầu cuối từng đôi một, tức là $\{1,n\},\{2,n-1\}\cdots$.
    
    Nếu $n$ là số lẻ, ta có thể tách riêng $n$ thành một nhóm, còn $n-1$ đỉnh còn lại ghép cặp từng đôi một, tức là $\{n\},\{1,n-1\},\{2,n-2\}\cdots$.
    
    Tính liên thông của đồ thị xây dựng theo cách này khi $n\ge 3$ rất dễ chứng minh, xin không trình bày thêm ở đây.
    
    Bài toán được giải quyết.

### Ví dụ 4

???+ note "[BZOJ 4971「Lydsy1708 月赛」记忆中的背包](https://vjudge.net/problem/BZOJ-4971)"
    Sau một ngày làm việc vất vả, Tiểu Q chìm vào giấc ngủ. Trong tâm trí cậu hiện lên khung cảnh lúc mới vào đại học học về bài toán cái túi 0-1 (0-1 Knapsack); khi đó Tiểu Q còn là sinh viên năm nhất ngây thơ đã giải được một bài toán cái túi 0-1 đơn giản. Bài toán đó như sau:
    
    Cho $n$ đồ vật, thể tích của mỗi đồ vật lần lượt là $v_1,v_2,\ldots,v_n$, hãy tính số cách chọn ra một số đồ vật (cũng có thể không chọn đồ vật nào) sao cho tổng thể tích bằng đúng $w$. Vì đáp án có thể rất lớn, bạn chỉ cần in ra kết quả lấy modulo $P$.
    
    Do thức đêm luyện đề trong thời gian dài, cậu chỉ nhìn thấy $w$ và $P$ trong dữ liệu đầu vào mẫu, cùng với đầu ra mẫu là $k$, chứ không nhìn rõ rốt cuộc có bao nhiêu đồ vật, cũng không nhìn rõ thể tích của từng đồ vật là bao nhiêu. Cho đến khi tỉnh giấc, Tiểu Q vẫn không nhìn rõ $n$ và $v$; hãy viết một chương trình giúp Tiểu Q nhớ lại dữ liệu đầu vào mẫu năm xưa.
    
    Gồm nhiều bộ test, dữ liệu thỏa mãn $50\le w\le20000$, $1\le P\le2^{30}$, $0\le k\le\min(20000,P-1)$; yêu cầu in ra $1\le n\le40$ đồ vật, và $1\le v_i\le20000$.

??? note "Hướng dẫn giải"
    Đây là một trong những bài toán xây dựng có mức độ tự do cao nhất. Điều này dẫn đến tình trạng không có manh mối, rất khó để bắt đầu.
    
    Vì $k<P$, ta có thể nghĩ đến việc xây dựng trực tiếp một tập hợp đồ vật có số cách chọn bằng đúng $k$.
    
    Một cách xây dựng là chọn $i$ đồ vật nhỏ có thể tích bằng $1$ và một số đồ vật lớn có thể tích $w-t$, trong đó $1\le i\le20$, $0\le t\le i$. Vì $i<w$ và $w-t\ge w-20>w/2$, mọi cách chọn lấp đầy vừa khít cái túi bắt buộc phải chọn đúng một đồ vật lớn.
    
    Gọi đóng góp của mỗi đồ vật lớn có thể tích $w-t$ vào số cách chọn là $C$, khi đó $C=\dbinom{i}{t}$, đóng góp của các đồ vật lớn khác nhau được cộng dồn lại. Ngay cả khi thể tích giống nhau, các đồ vật khác nhau vẫn được tính riêng biệt.
    
    Gọi $f_{i,j}$ là số đồ vật lớn tối thiểu khi có $i$ đồ vật thể tích $1$ và số cách chọn là $j$.
    
    Cố định $i$, đặt $f_{i,0}=0$, giá trị khởi tạo của các trạng thái còn lại là $+\infty$. Tính chuyển trạng thái theo cái túi không giới hạn (Unbounded Knapsack) theo thứ tự $j$ tăng dần:
    
    $$
    f_{i,j}=1+\min_{0\le t\le i;~C\le j}f_{i,j-C},\qquad 1\le j\le20000.
    $$
    
    Lưu lại giá trị $t$ đạt cực tiểu, ta có thể truy vết ra thể tích $w-t$ của từng đồ vật lớn. Tính toán với mọi $0\le k\le20000$ thu được $\min_{1\le i\le 20}(i+f_{i,k})\le 29<40$, do đó phạm vi tiền xử lý này là đủ.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/basic/code/construction/construction_1.cpp"
    ```
