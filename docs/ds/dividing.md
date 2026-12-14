author: Xarfa

## Giới thiệu

Cây phân hoạch là một cấu trúc dữ liệu dùng để giải quyết bài toán tìm phần tử lớn thứ $K$ trên đoạn, có hằng số và độ khó tiếp cận thấp hơn nhiều so với Cây phân đoạn bền bỉ (Persistent Segment Tree). Đồng thời, cây phân hoạch gắn liền với bài toán «lớn thứ $K$», nên đây là một cấu trúc dữ liệu dựa trên sắp xếp.

Kiến thức nền tảng: [Cây phân đoạn bền bỉ](persistent-seg.md#cây-chủ-tịch)

## Quá trình

### Dựng cây

Việc dựng cây phân hoạch tương đối đơn giản, nhưng so với các loại cây khác thì phức tạp hơn một chút.

![](./images/dividing-1.svg)

Như hình trên, mỗi tầng đều có một mảng trông có vẻ chưa được sắp xếp. Thực tế, mỗi con số được đánh dấu màu đỏ đều **sẽ được phân vào nút con trái**. Vậy quy tắc phân chia là gì? Đó là so sánh với **trung vị của tầng này**, nếu nhỏ hơn hoặc bằng trung vị thì phân sang bên trái, ngược lại phân sang bên phải. Tuy nhiên cần lưu ý một điểm ở đây: không phải hoàn toàn cứ **nhỏ hơn hoặc bằng là sang trái, ngược lại sang phải** một cách máy móc. Bởi vì có thể có nhiều giá trị bằng trung vị, và điều này còn liên quan nhất định đến tính chẵn lẻ của $N$. Phần cài đặt bên dưới có một cách xử lý rất khéo léo, các bạn có thể tham khảo trong mã nguồn.

Chúng ta không thể sắp xếp lại mỗi tầng ở mỗi lần phân chia, làm vậy không chỉ hằng số lớn mà ngay cả độ phức tạp lý thuyết cũng không đạt. Hãy nghĩ xem, để tìm trung vị, chỉ cần sắp xếp một lần là đủ. Tại sao? Ví dụ, khi tìm trung vị của đoạn $l, r$, thực chất đó chính là `num[mid]` sau khi đã sắp xếp xong.

Hai mảng quan trọng:

tree\[log(N),N]: chính là cây, cần lưu lại toàn bộ các giá trị, độ phức tạp không gian $O(n\log n)$.
toleft\[log(N),n]: chính là số lượng phần tử từ 1\~i ở mỗi tầng đi vào nút con trái; cần hiểu rằng đây là một mảng cộng dồn (Prefix Sum).

???+ note "Cài đặt"
    ```pascal
    procedure Build(left,right,deep:longint); // left, right biểu thị hai đầu mút của đoạn, deep là tầng thứ mấy
    var
      i,mid,same,ls,rs,flag:longint; // trong đó same dùng để cân bằng số lượng hai bên trái phải
    begin
      if left=right then exit; // đã xuống đến tầng đáy
      mid:=(left+right) >> 1;
      same:=mid-left+1;
      for i:=left to right do 
        if tree[deep,i]<num[mid] then
          dec(same);
      
      ls:=left; // con trỏ đầu tiên phân vào nút con trái
      rs:=mid+1; // con trỏ đầu tiên phân vào nút con phải
      for i:=left to right do
      begin
        flag:=0;
        if (tree[deep,i]<num[mid])or((tree[deep,i]=num[mid])and(same>0)) then // điều kiện phân vào bên trái
        begin
          flag:=1; tree[deep+1,ls]:=tree[deep,i]; inc(ls);
          if tree[deep,i]=num[mid] then // cân bằng số lượng trái phải
            dec(same);
        end
        else
        begin
          tree[deep+1,rs]:=tree[deep,i]; inc(rs);
        end;
        toleft[deep,i]:=toleft[deep,i-1]+flag;
      end;
      Build(left,mid,deep+1); // tiếp tục
      Build(mid+1,right,deep+1);
    end;
    ```

### Truy vấn

Trước tiên hãy nhắc lại một chút về Cây phân đoạn bền bỉ. Khi dùng Cây phân đoạn bền bỉ để tìm phần tử nhỏ thứ $K$ trên đoạn, ta lấy $K$ làm chuẩn: sang trái thì giữ nguyên $K$, sang phải thì phải trừ đi lượng đã sang trái; trong cây phân hoạch cũng tương tự như vậy.

Điểm khó hiểu khi truy vấn nằm ở việc **thu hẹp đoạn**. Ở hình dưới, đoạn cần truy vấn là từ $3$ đến $7$, khi xuống tầng tiếp theo ta chỉ cần truy vấn từ $2$ đến $3$. Tất nhiên, ta định nghĩa $[\text{left},\text{right}]$ là đoạn sau khi thu hẹp (đoạn mục tiêu), còn $[l,r]$ vẫn là đoạn của nút đang xét. Tại sao phải đánh dấu đoạn mục tiêu? Vì đó chính là **căn cứ để phán đoán đáp án nằm ở bên trái hay bên phải**.

![](./images/dividing-2.svg)

???+ note "Cài đặt"
    ```pascal
    function Query(left,right,k,l,r,deep:longint):longint;
    var
      mid,x,y,cnt,rx,ry:longint;
    begin
      if left=right then // viết là l=r cũng không sao, vì đoạn mục tiêu chắc chắn chứa đáp án
        exit(tree[deep,left]);
      mid:=(l+r) >> 1;
      x:=toleft[deep,left-1]-toleft[deep,l-1]; // số phần tử từ l đến left-1 đi vào nút con trái
      y:=toleft[deep,right]-toleft[deep,l-1]; // số phần tử từ l đến right đi vào nút con trái
      ry:=right-l-y; rx:=left-l-x; // ry là số phần tử từ l đến right đi vào nút con phải, rx là số phần tử từ l đến left đi vào nút con phải
      cnt:=y-x; // số phần tử từ left đến right đi vào nút con trái
      if cnt>=k then // kiến thức cơ bản của Cây phân đoạn bền bỉ
        Query:=Query(l+x,l+y-1,k,l,mid,deep+1) // l+x là thu hẹp biên trái, l+y-1 là thu hẹp biên phải. Với hình trên, tức là bỏ qua nút 1 và 2.
      else
        Query:=Query(mid+rx+1,mid+ry+1,k-cnt,mid+1,r,deep+1); // tương tự là thu hẹp đoạn, chỉ là chuyển sang bên phải. Lưu ý phải trừ cnt khỏi k.
    end;
    ```

## Tính chất

Độ phức tạp thời gian: Một lần truy vấn chỉ mất $O(\log n)$, với $m$ truy vấn sẽ là $O(m\log n)$.

Độ phức tạp không gian: Chỉ cần lưu trữ $O(n\log n)$ con số.

Kết quả đo thực tế: Cây phân đoạn bền bỉ: $1482 \text{ms}$, Cây phân hoạch: $889 \text{ms}$. (Không đệ quy, hằng số tương đối nhỏ)

## Ứng dụng của cây phân hoạch

Bài tập ví dụ: [Luogu P3157\[CQOI2011\] Cặp nghịch thế động](https://www.luogu.com.cn/problem/P3157)

> Tóm tắt đề bài: Cho một hoán vị gồm $n$ phần tử ($n\leq 10^5$), có $m$ truy vấn ($m\leq 5\times 10^4$), mỗi lần xóa một số trong hoán vị, hãy tính số cặp nghịch thế của hoán vị sau khi xóa số đó.

Bài này có thể dùng CDQ để giải trong thời gian $\Theta(n\log^2n)$ và không gian $\Theta(n)$, hơn nữa hằng số của CDQ cũng rất tốt.

Nếu bài toán này đổi thành bắt buộc trực tuyến (online), thông thường sẽ dùng cách giải cây lồng cây gồm Cây chỉ số nhị phân (Fenwick Tree / BIT) + Cây phân đoạn bền bỉ, độ phức tạp thời gian là $\Theta(n\log^2n)$, độ phức tạp không gian là $\Theta(n\log^2n)$, hằng số hơi lớn nhưng vẫn có thể qua bài.

Còn nếu sử dụng cây phân hoạch thì có thể giải trực tuyến bài này trong thời gian $\Theta(n\log^2n)$ và không gian $\Theta(n\log n)$, đồng thời hằng số cũng nhỏ hơn nhiều so với cách cây lồng cây. (Xấp xỉ ngang với CDQ.)

???+ warning "Lưu ý"
    Để thuận tiện cho việc cài đặt, bài viết này chia mảng lớn thành hai mảng nhỏ theo giá trị ở giữa vị trí, tức là cây phân hoạch ở phần dưới đây tương đương với quá trình sắp xếp trộn (Merge Sort), chứ không phải quá trình sắp xếp nhanh (Quick Sort). Mảng lớn ở tầng trên cùng là mảng đã sắp xếp, tầng dưới cùng là mảng ban đầu.

Đối với mỗi nút trong cây phân hoạch, ta gọi nó là nút phải khi và chỉ khi ở tầng tiếp theo nó được chia sang nút con phải, tức là những số có vị trí đứng sau trong mảng ban đầu; tương tự ta có thể định nghĩa nút trái. Nếu khi dựng cây ta sắp xếp tầng trên cùng thành mảng có thứ tự, tương tự như dùng sắp xếp trộn để đếm cặp nghịch thế, có thể thấy số cặp nghịch thế của một mảng chính là tổng số lượng nút phải đứng trước mỗi nút trái.

Tiếp tục xét thao tác xóa. Xóa một nút trái sẽ làm số cặp nghịch thế của toàn mảng giảm đi đúng bằng số lượng nút phải đứng trước nó, còn xóa một nút phải sẽ làm giảm đi số lượng nút trái đứng sau nó. Vậy ta có thể nghĩ đến việc duy trì động «số lượng nút phải đứng trước mỗi nút trái» và «số lượng nút trái đứng sau mỗi nút phải». Điều này có thể duy trì đơn giản bằng Cây chỉ số nhị phân (Fenwick Tree / BIT).

Lưu ý, khi duy trì bằng Cây chỉ số nhị phân (Fenwick Tree / BIT), chỉ được phép tính đóng góp trong cùng một khối của cây phân hoạch, không được nhảy ra ngoài khối. Với Cây chỉ số nhị phân (Fenwick Tree / BIT), có một cách xử lý khá khéo léo.

Xét phạm vi chỉ số của mỗi khối trên cây phân hoạch chắc chắn có dạng $[c\times 2^k+1,(c+1)\times 2^k]$, liệt kê như sau (do trong mã nguồn không cần xử lý tầng dưới cùng của cây phân hoạch, nên chỉ liệt kê đến tầng áp chót):

    [0001 0010] [0011 0100] [0101 0110] [0111 1000] [1001 1010] [1011 1100] [1101 1110] [1111 10000]  lev=1
    [0001 0010 0011 0100]   [0101 0110 0111 1000]   [1001 1010 1011 1100]   [1101 1110 1111 10000]    lev=2
    [0001 0010 0011 0100 0101 0110 0111 1000]       [1001 1010 1011 1100 1101 1110 1111 10000]        lev=3
    [0001 0010 0011 0100 0101 0110 0111 1000 1001 1010 1011 1100 1101 1110 1111 10000]                lev=4

Nhớ lại nguyên lý của Cây chỉ số nhị phân (Fenwick Tree / BIT), khi nhảy lên trên, mỗi lần ta thực hiện `x += lowbit(x)`. Chỉ cần khi nhảy lên không vượt ra ngoài khối thì sẽ chỉ ảnh hưởng đến các phần tử trong khối. Truy vấn theo hướng đi lên cũng tương tự.

Để đảm bảo khi nhảy lên không bị nhảy ra ngoài khối, chỉ cần thỏa mãn $lowbit(x)<2^{lev}$ là được.

Còn nhảy xuống dưới lại là một cách xử lý hoàn toàn khác. Chỉ số của mỗi khối nếu biểu diễn theo 0-index thì sẽ có dạng $[c\times 2^k,(c+1)\times 2^k)$. Khi đó, chỉ cần dịch phải giá trị của một chỉ số đi $k$ bit là có thể biết nó thuộc khối nào. Khi nhảy xuống, ở mỗi bước chỉ cần kiểm tra xem có bị nhảy ra ngoài khối hay không là được.

Cần lưu ý rằng, Cây chỉ số nhị phân (Fenwick Tree / BIT) được cài đặt theo phương pháp này sẽ truy cập tới chỉ số lớn nhất là lũy thừa nguyên của 2 gần n nhất, do đó kích thước mảng không được khai báo vừa đúng n.

Do cần sửa đổi ở $\log n$ tầng, và độ phức tạp thời gian khi sửa đổi ở tầng thứ $k$ là $\Theta(k)$, nên độ phức tạp thời gian cuối cùng là $\Theta(n\log n+m\log^2n)$.

Mã nguồn đính kèm:

```cpp
--8<-- "docs/ds/code/dividing/dividing_1.cpp"
```

## Lời kết

Bài viết tham khảo: [Liên kết](https://blog.csdn.net/littlewhite520/article/details/70250722).
